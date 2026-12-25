/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

#include "rules_image.h"

static bool read_whole(void *, const char *text, manifest_value_t *v)
{
    v->kind = MANIFEST_WHOLE;
    v->whole = strtoll(text, nullptr, 10);
    return (true);
}

static int find_none(void *, const char *const *, uint32_t,
    manifest_found_t *)
{
    return (0);
}

static void tell_none(void *, const manifest_told_t *)
{
}

static int64_t state_scratch(const image_t *im, const manifest_t *who)
{
    static const manifest_host_t HOST = { nullptr, read_whole, find_none,
        nullptr, nullptr, tell_none };
    manifest_made_t made = {};
    const manifest_module_t m = { &HOST, who, im->bytes, im->len, &made };
    const manifest_value_t *v = manifest_state_key(&m, "scratch");
    const int64_t got = v ? v->whole : -1;

    manifest_free(&made);
    return (got);
}

bool rule_own(gen_t *g, uint64_t seed, bool mutant)
{
    static said_t s;
    static image_t im;
    manifest_t who;
    int64_t want = 1 + (int64_t)gen_below(g, 65'536);
    int64_t got = 0;

    say(g, &s, 0);
    s.len += (size_t)sprintf(s.text + s.len, "scratch=%" PRId64, want) + 1;
    make(g, &im, &s);
    g->reach[im.kind]++;
    if (manifest_read(im.bytes, im.len, &who))
        return (printf("seed %" PRIu64 ": no manifest\n", seed), false);
    gen_fill(g, im.bytes, im.text_at);
    gen_fill(g, im.bytes + im.len, IMAGE_MOST - im.len);
    got = state_scratch(&im, &who);
    if (got != want + (mutant ? 1 : 0))
        return (printf("seed %" PRIu64 ": the default of an image of kind %d "
            "is %" PRId64 "\n", seed, (int)im.kind, got), false);
    return (true);
}
