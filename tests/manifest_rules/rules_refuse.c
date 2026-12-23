/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#include "rules_image.h"

static const char *const WHY[REFUSALS] = {
    "neither a wasm module nor a library", "no manifest",
    "its manifest has a word with no zero byte at its end",
    "its manifest is empty", "states no abi",
    "its manifest does not begin with who it is",
    "its identity has more than 127 bytes", "states pinned twice",
    "states a pinned that cannot be", "states a abi that cannot be",
    "states a abi that cannot be", "states no abi"
};

static void trigger(image_t *im, const said_t *s, int fault)
{
    unsigned char *text = im->bytes + im->text_at;

    if (fault == 0)
        im->bytes[1] = 'X';
    if (fault == 1)
        im->bytes[im->name_at]++;
    if (fault == 2)
        text[s->len - 1] = 'x';
    if (fault == 3)
        text[0] = '\0';
    if (fault == 4)
        text[s->abi_at + 2] = 'j';
    if (fault == 5)
        text[s->colon_at] = '_';
}

bool rule_refuse(gen_t *g, uint64_t seed, bool mutant)
{
    said_t s;
    image_t im;
    got_t got;

    for (int fault = 0; fault < REFUSALS; fault++) {
        say(g, &s, mutant ? -1 : fault);
        make(g, &im, &s);
        if (!mutant)
            trigger(&im, &s, fault);
        got = read_copy(&im, im.len, &s);
        g->reach[fault] += got.why && !strcmp(got.why, WHY[fault]);
        if (!got.why || strcmp(got.why, WHY[fault]))
            return (printf("seed %" PRIu64 ": refusal %d gives '%s'\n", seed,
                fault, got.why ? got.why : "(read)"), false);
    }
    return (true);
}
