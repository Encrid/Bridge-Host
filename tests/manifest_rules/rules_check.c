/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rules_image.h"

static bool same(const manifest_t *m, const said_t *s, const image_t *im)
{
    return (!strcmp(m->identity, s->identity) && m->abi == s->abi
        && !strcmp(m->config, s->config) && !strcmp(m->settings, s->settings)
        && m->pinned == s->pinned && m->reloadable == s->reloadable
        && !strcmp(m->backend, im->backend));
}

got_t read_copy(const image_t *im, size_t len, const said_t *s)
{
    unsigned char *copy = calloc(im->len + IMAGE_SPACE, 1);
    manifest_t m;
    got_t got = { "no memory", false, false };

    if (!copy)
        return (got);
    memcpy(copy, im->bytes, len);
    got.why = manifest_read(copy, len, &m);
    got.same = !got.why && same(&m, s, im);
    got.named = m.identity[0] != '\0';
    free(copy);
    return (got);
}

bool rule_read(gen_t *g, uint64_t seed, bool mutant)
{
    static said_t s;
    static image_t im;
    got_t got;

    say(g, &s, 0);
    if (g->index % 5 == 4)
        say_long(&s, WORDS_MOST);
    make(g, &im, &s);
    got = read_copy(&im, im.len - (mutant ? 1 : 0), &s);
    g->reach[im.kind]++;
    g->reach[FORMATS] += strlen(s.identity) == 127;
    g->reach[FORMATS + 1] += s.len == WORDS_MOST;
    if (!got.same)
        return (printf("seed %" PRIu64 ": %s image reads '%s'\n", seed,
            im.backend, got.why ? got.why : "(other)"), false);
    return (true);
}

static bool cut_fails(const image_t *im, const said_t *s, size_t cut,
    bool mutant)
{
    got_t got = read_copy(im, cut, s);
    bool whole = cut + (mutant ? 1 : 0) >= im->len;

    if (whole && !got.same)
        return (printf("cut %zu of %zu is not read\n", cut, im->len), true);
    if (!whole && (!got.why || got.named))
        return (printf("cut %zu of %zu is read\n", cut, im->len), true);
    return (false);
}

bool rule_cut(gen_t *g, uint64_t seed, bool mutant)
{
    static said_t s;
    static image_t im;

    say(g, &s, 0);
    make(g, &im, &s);
    g->reach[im.kind]++;
    for (size_t cut = 0; cut <= im.len; cut++)
        if (cut_fails(&im, &s, cut, mutant))
            return (printf("seed %" PRIu64 ": an image of kind %d cut at a "
                "byte fails\n", seed, (int)im.kind), false);
    return (true);
}
