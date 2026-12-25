/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "edits.h"

static bool same_words(const edits_file_t *f, const edits_due_t *due)
{
    manifest_t m = {};
    const char *why = manifest_read(f->bytes, f->len, &m);
    const char *said = why ? why : "";

    if (strcmp(said, due->why))
        return (printf("reads '%s', not '%s'\n", said, due->why) < 0);
    if (!m.backend != !due->m.backend || (m.backend && strcmp(m.backend,
        due->m.backend)))
        return (printf("has another backend\n") < 0);
    return (why || (!strcmp(m.identity, due->m.identity)
        && !strcmp(m.config, due->m.config) && m.abi == due->m.abi
        && !strcmp(m.settings, due->m.settings) && m.size == due->m.size
        && m.pinned == due->m.pinned && m.reloadable == due->m.reloadable
        && m.taken == due->m.taken) || printf("has other words\n") < 0);
}

static bool same_keys(gen_t *g, const edits_file_t *f)
{
    static const char *const KEYS[] = { "scratch", "abi", "config", "",
        "scratc", "m:ab@12", "abi=1", "pinned" };
    const char *key = nullptr;
    const char *value = nullptr;
    size_t at = 0;
    uint32_t due = 0;

    for (uint32_t i = 0; i < 4; i++) {
        key = KEYS[gen_below(g, 8)];
        due = edits_count(f, key, &at);
        if (manifest_get_value(f->bytes, f->len, key, &value) != due
            || (due && (const unsigned char *)value != f->bytes + at))
            return (printf("has another count or value of %s\n", key) < 0);
    }
    return (true);
}

static bool check(gen_t *g, const image_t *im, bool mutant)
{
    unsigned char *copy = malloc(im->len + 1);
    const edits_file_t f = { copy, im->len };
    edits_due_t due = {};
    bool same = false;

    if (!copy)
        return (printf("no memory\n") < 0);
    memcpy(copy, im->bytes, im->len);
    edits_words(&f, &due);
    g->reach[due.why[0] ? FORMATS : im->kind]++;
    if (mutant)
        strcpy(due.why, "mutant");
    same = same_words(&f, &due) && same_keys(g, &f);
    free(copy);
    return (same);
}

bool rule_edits(gen_t *g, uint64_t seed, bool mutant)
{
    static said_t s;
    static image_t im;
    bool same = true;

    for (uint32_t i = 0; same && i < EDITS_TURNS; i++) {
        edits_say(g, &s);
        make(g, &im, &s);
        edits_change(g, &im);
        same = check(g, &im, mutant);
    }
    if (!same)
        printf("seed %" PRIu64 ": a changed file of kind %d reads another "
            "way\n", seed, (int)im.kind);
    return (same);
}
