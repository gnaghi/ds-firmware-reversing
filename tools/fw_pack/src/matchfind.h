#ifndef MATCHFIND_H
#define MATCHFIND_H

#include <stdint.h>
#include <stddef.h>

/*
 * Hash-chain match finder shared by the two encoders.
 * For every position it lists up to MF_MAX_CANDIDATES earlier matches of at least 3 bytes,
 * each with its distance (1 = previous byte) and length, longest first per distance.
 */

#define MF_MAX_CANDIDATES 12

typedef struct {
    uint32_t distance;
    uint32_t length;
} Match;

typedef struct {
    const uint8_t *data;
    size_t         size;
    uint32_t       window;        /* largest distance allowed */
    uint32_t       min_distance;  /* smallest distance allowed (2 for the BIOS LZ77) */
    uint32_t       max_length;
    uint32_t       chain_depth;
    int32_t       *head;          /* 64K hash heads */
    int32_t       *prev;          /* one link per position */
} MatchFinder;

int  mf_init(MatchFinder *mf, const uint8_t *data, size_t size, uint32_t window,
             uint32_t min_distance, uint32_t max_length, uint32_t chain_depth);
void mf_free(MatchFinder *mf);

/* Matches at `pos` (positions must be queried in increasing order, each exactly once).
   Returns the number of entries written to `out`. */
int  mf_find(MatchFinder *mf, size_t pos, Match *out);

#endif /* MATCHFIND_H */
