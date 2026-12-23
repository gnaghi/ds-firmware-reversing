#include "huff_enc.h"
#include "matchfind.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WINDOW        2048
#define MIN_LENGTH    3
#define MAX_LENGTH    258
#define T0_SYMBOLS    512     /* 0..255 literal, 256..511 length (symbol = length + 253) */
#define T1_SYMBOLS    2048    /* distance - 1 */
#define T0_LEAF_BITS  9
#define T1_LEAF_BITS  11
#define MAX_CODE_BITS 32      /* the decoder allows 128; 32 keeps codes in one word */
#define PASSES        4

/* ---- Huffman tree ---- */

typedef struct {
    int      child[2];   /* -1 for a leaf */
    int      symbol;
    uint64_t weight;
} Node;

typedef struct {
    Node    *nodes;
    int      root;
    int      symbol_count;
    uint32_t code[T1_SYMBOLS];
    uint8_t  length[T1_SYMBOLS];   /* 0 = symbol not in the tree */
} Tree;

static void assign_codes(Tree *tree, int node, uint32_t code, int depth)
{
    Node *n = &tree->nodes[node];
    if (n->child[0] < 0) {
        tree->code[n->symbol] = code;
        tree->length[n->symbol] = (uint8_t)depth;
        return;
    }
    assign_codes(tree, n->child[0], code << 1, depth + 1);
    assign_codes(tree, n->child[1], (code << 1) | 1, depth + 1);
}

static int max_depth(const Tree *tree, int node)
{
    const Node *n = &tree->nodes[node];
    if (n->child[0] < 0)
        return 0;
    int a = max_depth(tree, n->child[0]), b = max_depth(tree, n->child[1]);
    return 1 + (a > b ? a : b);
}

/* Builds a Huffman tree over the symbols with a non-zero count (at least two leaves). */
static void build_tree(Tree *tree, const uint64_t *counts, int symbol_count)
{
    uint64_t *weights = malloc(symbol_count * sizeof(uint64_t));
    memcpy(weights, counts, symbol_count * sizeof(uint64_t));

    for (;;) {
        int used = 0;
        for (int s = 0; s < symbol_count; s++)
            used += weights[s] != 0;
        for (int s = 0; used < 2; s++)          /* a tree needs an internal root */
            if (weights[s] == 0) { weights[s] = 1; used++; }

        free(tree->nodes);
        tree->nodes = malloc((2 * used) * sizeof(Node));
        tree->symbol_count = symbol_count;
        int *heap = malloc(used * sizeof(int));  /* simple O(n^2) selection: n <= 2048 */
        int live = 0, node_count = 0;
        for (int s = 0; s < symbol_count; s++) {
            if (weights[s] == 0)
                continue;
            Node *n = &tree->nodes[node_count];
            n->child[0] = n->child[1] = -1;
            n->symbol = s;
            n->weight = weights[s];
            heap[live++] = node_count++;
        }
        while (live > 1) {
            int pick[2];
            for (int k = 0; k < 2; k++) {
                int best = 0;
                for (int i = 1; i < live; i++)
                    if (tree->nodes[heap[i]].weight < tree->nodes[heap[best]].weight)
                        best = i;
                pick[k] = heap[best];
                heap[best] = heap[--live];
            }
            Node *n = &tree->nodes[node_count];
            n->child[0] = pick[0];
            n->child[1] = pick[1];
            n->symbol = -1;
            n->weight = tree->nodes[pick[0]].weight + tree->nodes[pick[1]].weight;
            heap[live++] = node_count++;
        }
        tree->root = heap[0];
        free(heap);

        if (max_depth(tree, tree->root) <= MAX_CODE_BITS)
            break;
        for (int s = 0; s < symbol_count; s++)  /* flatten and retry */
            if (weights[s])
                weights[s] = (weights[s] >> 1) | 1;
    }
    free(weights);

    memset(tree->length, 0, sizeof tree->length);
    assign_codes(tree, tree->root, 0, 0);
}

/* ---- bit writer (32-bit big-endian words, MSB first) ---- */

typedef struct {
    uint8_t *buf;
    size_t   bytes;
    size_t   capacity;
    uint64_t acc;
    int      acc_bits;
} BitWriter;

static void bw_put(BitWriter *bw, uint32_t value, int bits)
{
    for (int i = bits - 1; i >= 0; i--) {
        bw->acc = (bw->acc << 1) | ((value >> i) & 1);
        if (++bw->acc_bits == 32) {
            if (bw->bytes + 4 > bw->capacity) {
                bw->capacity = bw->capacity * 2 + 64;
                bw->buf = realloc(bw->buf, bw->capacity);
            }
            for (int k = 0; k < 4; k++)
                bw->buf[bw->bytes++] = (uint8_t)(bw->acc >> (24 - 8 * k));
            bw->acc = 0;
            bw->acc_bits = 0;
        }
    }
}

/* pads the last word and adds the spare word the decoder may prefetch */
static void bw_finish(BitWriter *bw)
{
    if (bw->acc_bits)
        bw_put(bw, 0, 32 - bw->acc_bits);
    bw_put(bw, 0, 32);
}

static void write_tree(BitWriter *bw, const Tree *tree, int node, int leaf_bits)
{
    const Node *n = &tree->nodes[node];
    if (n->child[0] < 0) {
        bw_put(bw, 0, 1);
        bw_put(bw, (uint32_t)n->symbol, leaf_bits);
        return;
    }
    bw_put(bw, 1, 1);
    write_tree(bw, tree, n->child[0], leaf_bits);
    write_tree(bw, tree, n->child[1], leaf_bits);
}

/* ---- encoder ---- */

typedef struct {
    uint16_t length;     /* 1 = literal */
    uint16_t distance;
} Token;

uint8_t *huff_encode(const uint8_t *data, size_t size, size_t *out_size)
{
    if (size == 0 || size > 0xFFFFFF)
        return NULL;

    /* candidate matches of every position */
    uint8_t *match_count = malloc(size);
    Match   *matches = malloc(size * MF_MAX_CANDIDATES * sizeof(Match));
    MatchFinder mf;
    if (!match_count || !matches || mf_init(&mf, data, size, WINDOW, 1, MAX_LENGTH, 128) != 0)
        return NULL;
    for (size_t pos = 0; pos < size; pos++)
        match_count[pos] = (uint8_t)mf_find(&mf, pos, &matches[pos * MF_MAX_CANDIDATES]);
    mf_free(&mf);

    uint32_t t0_cost[T0_SYMBOLS], t1_cost[T1_SYMBOLS];
    for (int s = 0; s < T0_SYMBOLS; s++) t0_cost[s] = 9;
    for (int s = 0; s < T1_SYMBOLS; s++) t1_cost[s] = 11;

    uint32_t *cost = malloc((size + 1) * sizeof(uint32_t));
    Token    *step = malloc((size + 1) * sizeof(Token));
    Token    *tokens = malloc(size * sizeof(Token));
    uint8_t  *best = NULL;
    size_t    best_size = SIZE_MAX;
    Tree t0 = {0}, t1 = {0};

    for (int pass = 0; pass < PASSES; pass++) {
        /* optimal parse with the current symbol costs */
        for (size_t i = 1; i <= size; i++)
            cost[i] = UINT32_MAX;
        cost[0] = 0;
        for (size_t pos = 0; pos < size; pos++) {
            uint32_t base = cost[pos];
            uint32_t lit = base + t0_cost[data[pos]];
            if (lit < cost[pos + 1]) {
                cost[pos + 1] = lit;
                step[pos + 1].length = 1;
            }
            const Match *m = &matches[pos * MF_MAX_CANDIDATES];
            uint32_t length = MIN_LENGTH;
            for (int c = 0; c < match_count[pos]; c++) {
                uint32_t dist_cost = t1_cost[m[c].distance - 1];
                for (; length <= m[c].length; length++) {
                    uint32_t ref = base + t0_cost[length + 253] + dist_cost;
                    if (ref < cost[pos + length]) {
                        cost[pos + length] = ref;
                        step[pos + length].length = (uint16_t)length;
                        step[pos + length].distance = (uint16_t)m[c].distance;
                    }
                }
            }
        }
        size_t token_count = 0;
        for (size_t pos = size; pos > 0; pos -= step[pos].length)
            token_count++;
        size_t t = token_count;
        for (size_t pos = size; pos > 0; pos -= step[pos].length)
            tokens[--t] = step[pos];

        /* trees from the symbol counts */
        uint64_t c0[T0_SYMBOLS] = {0}, c1[T1_SYMBOLS] = {0};
        size_t in = 0;
        for (t = 0; t < token_count; t++) {
            if (tokens[t].length == 1) c0[data[in]]++;
            else { c0[tokens[t].length + 253]++; c1[tokens[t].distance - 1]++; }
            in += tokens[t].length;
        }
        build_tree(&t0, c0, T0_SYMBOLS);
        build_tree(&t1, c1, T1_SYMBOLS);

        /* emit both streams */
        BitWriter s0 = {0}, s1 = {0};
        write_tree(&s0, &t0, t0.root, T0_LEAF_BITS);
        write_tree(&s1, &t1, t1.root, T1_LEAF_BITS);
        in = 0;
        for (t = 0; t < token_count; t++) {
            if (tokens[t].length == 1) {
                bw_put(&s0, t0.code[data[in]], t0.length[data[in]]);
            } else {
                int ls = tokens[t].length + 253, ds = tokens[t].distance - 1;
                bw_put(&s0, t0.code[ls], t0.length[ls]);
                bw_put(&s1, t1.code[ds], t1.length[ds]);
            }
            in += tokens[t].length;
        }
        bw_finish(&s0);
        bw_finish(&s1);

        size_t total = 12 + s0.bytes + s1.bytes;
        if (total < best_size) {
            free(best);
            best = malloc(total);
            uint32_t w0 = (uint32_t)(total << 2) | 0x80000000u;
            uint32_t w1 = (uint32_t)size | 0x80000000u;
            uint32_t w2 = (uint32_t)(12 + s0.bytes);
            for (int k = 0; k < 4; k++) {
                best[k]     = (uint8_t)(w0 >> (8 * k));          /* little-endian */
                best[4 + k] = (uint8_t)(w1 >> (24 - 8 * k));     /* big-endian */
                best[8 + k] = (uint8_t)(w2 >> (24 - 8 * k));     /* big-endian */
            }
            memcpy(best + 12, s0.buf, s0.bytes);
            memcpy(best + 12 + s0.bytes, s1.buf, s1.bytes);
            best_size = total;
        }
        free(s0.buf);
        free(s1.buf);

        /* costs for the next pass; unused symbols cost a little more than the longest code */
        uint32_t longest0 = 0, longest1 = 0;
        for (int s = 0; s < T0_SYMBOLS; s++) if (t0.length[s] > longest0) longest0 = t0.length[s];
        for (int s = 0; s < T1_SYMBOLS; s++) if (t1.length[s] > longest1) longest1 = t1.length[s];
        for (int s = 0; s < T0_SYMBOLS; s++) t0_cost[s] = t0.length[s] ? t0.length[s] : longest0 + 2;
        for (int s = 0; s < T1_SYMBOLS; s++) t1_cost[s] = t1.length[s] ? t1.length[s] : longest1 + 2;
    }

    free(t0.nodes);
    free(t1.nodes);
    free(cost);
    free(step);
    free(tokens);
    free(matches);
    free(match_count);
    *out_size = best_size;
    return best;
}
