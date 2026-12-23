#include "lz77_enc.h"
#include "matchfind.h"
#include <stdlib.h>
#include <string.h>

#define LZ_WINDOW      4096
#define LZ_MIN_DIST    2
#define LZ_MIN_LENGTH  3
#define LZ_MAX_LENGTH  18
#define COST_LITERAL   9    /* flag bit + 1 byte */
#define COST_REFERENCE 17   /* flag bit + 2 bytes */

uint8_t *lz77_encode(const uint8_t *data, size_t size, size_t *out_size)
{
    if (size & 1 || size > 0xFFFFFF)
        return NULL;

    /* optimal parse: cost[i] = fewest bits for the first i bytes */
    uint32_t *cost = malloc((size + 1) * sizeof(uint32_t));
    uint32_t *step_length = malloc((size + 1) * sizeof(uint32_t));   /* 1 = literal */
    uint32_t *step_distance = malloc((size + 1) * sizeof(uint32_t));
    MatchFinder mf;
    if (!cost || !step_length || !step_distance ||
        mf_init(&mf, data, size, LZ_WINDOW, LZ_MIN_DIST, LZ_MAX_LENGTH, 256) != 0)
        return NULL;

    for (size_t i = 1; i <= size; i++)
        cost[i] = UINT32_MAX;
    cost[0] = 0;

    Match matches[MF_MAX_CANDIDATES];
    for (size_t pos = 0; pos < size; pos++) {
        int count = mf_find(&mf, pos, matches);
        if (cost[pos] + COST_LITERAL < cost[pos + 1]) {
            cost[pos + 1] = cost[pos] + COST_LITERAL;
            step_length[pos + 1] = 1;
        }
        uint32_t length = LZ_MIN_LENGTH;
        for (int c = 0; c < count; c++) {
            for (; length <= matches[c].length; length++) {
                if (cost[pos] + COST_REFERENCE < cost[pos + length]) {
                    cost[pos + length] = cost[pos] + COST_REFERENCE;
                    step_length[pos + length] = length;
                    step_distance[pos + length] = matches[c].distance;
                }
            }
        }
    }
    mf_free(&mf);

    /* walk back to collect the tokens in order */
    size_t token_count = 0;
    for (size_t pos = size; pos > 0; pos -= step_length[pos])
        token_count++;
    uint32_t *tokens = malloc(token_count * 2 * sizeof(uint32_t));
    size_t t = token_count;
    for (size_t pos = size; pos > 0; pos -= step_length[pos]) {
        t--;
        tokens[2 * t] = step_length[pos];
        tokens[2 * t + 1] = step_distance[pos];
    }

    /* emit */
    uint8_t *out = malloc(4 + size + size / 8 + 16);
    size_t o = 0;
    out[o++] = 0x10;
    out[o++] = (uint8_t)size;
    out[o++] = (uint8_t)(size >> 8);
    out[o++] = (uint8_t)(size >> 16);
    size_t in = 0;
    for (t = 0; t < token_count;) {
        size_t flag_pos = o++;
        uint8_t flags = 0;
        for (int bit = 7; bit >= 0 && t < token_count; bit--, t++) {
            uint32_t length = tokens[2 * t];
            if (length == 1) {
                out[o++] = data[in];
            } else {
                uint32_t disp = tokens[2 * t + 1] - 1;
                flags |= (uint8_t)(1 << bit);
                out[o++] = (uint8_t)(((length - 3) << 4) | (disp >> 8));
                out[o++] = (uint8_t)disp;
            }
            in += length;
        }
        out[flag_pos] = flags;
    }

    free(tokens);
    free(cost);
    free(step_length);
    free(step_distance);
    *out_size = o;
    return out;
}
