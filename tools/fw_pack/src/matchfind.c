#include "matchfind.h"
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 0x10000

static uint32_t hash3(const uint8_t *p)
{
    return ((uint32_t)p[0] << 8 ^ (uint32_t)p[1] << 4 ^ (uint32_t)p[2]) * 2654435761u >> 16;
}

int mf_init(MatchFinder *mf, const uint8_t *data, size_t size, uint32_t window,
            uint32_t min_distance, uint32_t max_length, uint32_t chain_depth)
{
    mf->data = data;
    mf->size = size;
    mf->window = window;
    mf->min_distance = min_distance;
    mf->max_length = max_length;
    mf->chain_depth = chain_depth;
    mf->head = malloc(HASH_SIZE * sizeof(int32_t));
    mf->prev = malloc((size + 1) * sizeof(int32_t));
    if (!mf->head || !mf->prev)
        return -1;
    for (size_t i = 0; i < HASH_SIZE; i++)
        mf->head[i] = -1;
    return 0;
}

void mf_free(MatchFinder *mf)
{
    free(mf->head);
    free(mf->prev);
}

int mf_find(MatchFinder *mf, size_t pos, Match *out)
{
    const uint8_t *data = mf->data;
    int count = 0;

    if (pos + 3 > mf->size) {
        mf->prev[pos] = -1;
        return 0;
    }

    uint32_t h = hash3(data + pos);
    uint32_t limit = mf->max_length;
    if (limit > mf->size - pos)
        limit = (uint32_t)(mf->size - pos);

    uint32_t best_length = 2;
    uint32_t depth = 0;
    for (int32_t cand = mf->head[h]; cand >= 0 && depth < mf->chain_depth; cand = mf->prev[cand], depth++) {
        uint32_t distance = (uint32_t)(pos - (size_t)cand);
        if (distance > mf->window)
            break;
        if (distance < mf->min_distance)
            continue;
        if (data[cand + best_length] != data[pos + best_length] && best_length < limit)
            continue;
        uint32_t length = 0;
        while (length < limit && data[cand + length] == data[pos + length])
            length++;
        if (length > best_length) {
            /* keep only strictly longer matches: shorter lengths are reachable at a
               smaller (cheaper or equal) distance from the earlier, nearer candidates */
            best_length = length;
            if (count < MF_MAX_CANDIDATES) {
                out[count].distance = distance;
                out[count].length = length;
                count++;
            } else {
                out[count - 1].distance = distance;
                out[count - 1].length = length;
            }
            if (length == limit)
                break;
        }
    }

    mf->prev[pos] = mf->head[h];
    mf->head[h] = (int32_t)pos;
    return count;
}
