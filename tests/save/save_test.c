/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rows.h"
#include "reads.h"
#include "world.h"

static void write_save(test_t *t, uint32_t only_count,
    enum setup_change change)
{
    save_source_t s = world_get_source(&t->from);
    uint8_t again[SAVE_ROOM];
    size_t size;

    s.only = only_count ? t->only : nullptr;
    s.only_count = only_count;
    size = save_size(&s);
    printf("size: %zu\n", size);
    printf("small: %zu\n", save_write(&s, t->bytes,
        size - (change != CHANGE_FIT)));
    t->len = save_write(&s, t->bytes, SAVE_ROOM);
    t->from.rows[4][0].cell[0] += change == CHANGE_MOVED;
    printf("again: %s\n", save_write(&s, again, SAVE_ROOM) == t->len
        && !memcmp(again, t->bytes, t->len) ? "same" : "differs");
}

static int load_save(test_t *t)
{
    save_target_t target = world_get_target(&t->into);
    save_result_t r;
    int failed;

    t->c.bytes = t->bytes;
    t->c.len = t->len;
    failed = save_load(&target, &t->c, &r);
    if (failed)
        printf("refused: %s\n", r.why);
    printf("loaded: types %u, entities %u, values %u, losses %u\n", r.types,
        r.entities, r.values, r.losses);
    printf("lost: %s\ncut: %u %s\n", r.lost, r.cuts,
        r.cut);
    world_print(&t->into);
    return (failed);
}

static const setup_t SETUPS[] = {
    { "same", "same", "same", 0, false, {} },
    { "less", "same", "less", 0, false, {} },
    { "refuse", "same", "refuse", 0, false, {} },
    { "longloss", "same", "longloss", 0, false, {} },
    { "badloss", "same", "badloss", 0, false, {} },
    { "rowfail", "same", "rowfail", 0, false, {} },
    { "notag", "same", "notag", 0, false, {} },
    { "noinv", "same", "noinv", 0, false, {} },
    { "untoggle", "same", "untoggle", 0, false, {} },
    { "baddesc", "same", "same", 6, false, {} },
    { "badsource", "bad", "same", 0, false, {} },
    { "deep", "deep", "same", 0, false, {} },
    { "noset", "noset", "same", 0, false, {} },
    { "openloss", "same", "openloss", 0, false, {} },
    { "nonames", "same", "nonames", 0, false, {} },
    { "tiny", "same", "same", 7, false, {} },
    { "huge", "same", "same", 8, false, {} },
    { "null", "same", "same", 9, false, {} },
    { "empty", "same", "same", 10, false, {} },
    { "odd", "same", "same", 11, false, {} },
    { "taken", "same", "same", 0, true, {} },
    { "nospawn", "same", "same", 1, false, {} },
    { "noattach", "same", "same", 2, false, {} },
    { "notext", "same", "same", 3, false, {} },
    { "partspawn", "same", "same", 4, false, {} },
    { "nobit", "same", "same", 5, false, {} },
    { "refs", "refs", "refs", 0, false, {} },
    { "overlap", "same", "overlap", 0, false, {} },
    { "lostsub", "same", "noset", 0, false, {} },
    { "lists", "lists", "lists", 0, false, {} },
    { "widelists", "lists", "widelists", 0, false, {} },
    { "itemrefuse", "lists", "lists", 12, false, {} },
    { "itemprobe", "lists", "lists", 13, false, {} },
    { "mapfail", "lists", "lists", 14, false, {} },
    { "nolists", "lists", "same", 0, false, {} },
    { "lostitem", "lostitem", "same", 0, false, {} },
    { "roomless", "roomless", "same", 0, false, {} },
    { "pastlist", "lists", "pastlist", 0, false, {} },
    { "shiftlists", "lists", "shiftlists", 0, false, {} },
    { "turnlists", "lists", "turnlists", 0, false, {} },
    { "badkind", "same", "badkind", 0, false, {} },
    { "links", "links", "links", 0, false, {} },
    { "plain", "plain", "plain", 0, false, {} },
    { "overfirst", "same", "overfirst", 0, false, {} }
};
constexpr uint32_t SETUP_COUNT = sizeof(SETUPS) / sizeof(SETUPS[0]);
static bool read_words(test_t *t, enum setup_change change, int count,
    char **words)
{
    bool scoped = !strcmp(words[3], "only");
    uint32_t only = 0;

    t->c.ids = strcmp(words[2], "keep") ? SAVE_NEW_IDS : SAVE_KEEP_IDS;
    t->c.ids = strcmp(words[2], "bad") ? t->c.ids : 3;
    t->c.losses = (const char *const *)words + 4;
    t->c.loss_count = scoped ? 0 : (uint32_t)(count - 4);
    for (int i = 4; i < count && scoped; i++)
        t->only[only++] = strtoull(words[i], nullptr, 10);
    world_fill(&t->from);
    world_change(&t->from, change);
    write_save(t, only, change);
    return (scoped || words[3][0] == '-' || forge(words[3], t->bytes, &t->len));
}

static int run(int count, char **words)
{
    static test_t t;
    const setup_t *s = SETUPS;
    enum setup_change change = count >= 4 ? world_find_change(words[1])
        : CHANGE_NONE;
    const char *name = change || count < 4 ? "same" : words[1];

    while (count >= 4 && s < SETUPS + SETUP_COUNT && strcmp(s->name, name))
        s++;
    if (count < 4 || s == SETUPS + SETUP_COUNT)
        return (save_run_other(count, words));
    t = (test_t){};
    if (!world_shape(&t.from, s->from) || !world_shape(&t.into, s->shape))
        return (2);
    t.into.refuse = s->refuse;
    if (s->taken)
        t.into.spawned[t.into.spawn_count++] = 9;
    if (!read_words(&t, change, count, words))
        return (2);
    return (load_save(&t));
}

int main(int argc, char **argv)
{
    return (argc > 1 ? run(argc, argv) : rows_run(run));
}
