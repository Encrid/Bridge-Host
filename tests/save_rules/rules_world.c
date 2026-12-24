/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rules_save.h"

uint32_t rule_cell_size(const world_t *w, uint32_t type)
{
    const bridge_declared_t *d = w->types[type].described[0].at;

    return (d ? d->size : 0);
}

void rule_spoil(uint64_t *x, uint8_t *at, uint32_t len)
{
    for (uint32_t i = 0; i < len; i++)
        at[i] = (uint8_t)rule_next(x);
}

void rule_make_world(world_t *w, uint64_t *x)
{
    *w = (world_t){};
    (void)world_shape(w, "lists");
    world_fill(w);
    rule_spoil(x, w->rows[0][0].cell, 16);
    rule_spoil(x, w->rows[0][1].cell, 16);
    w->rows[0][0].on = rule_next(x) & 1;
    w->rows[0][1].on = rule_next(x) & 1;
    w->rows[0][0].on |= !rule_reach()->index;
    w->rows[0][1].on &= rule_reach()->index != 0;
    rule_spoil(x, w->rows[3][0].cell, rule_cell_size(w, 3));
    rule_spoil(x, w->rows[4][0].cell, rule_cell_size(w, 4));
    w->rows[2][0].cell[13] = (uint8_t)rule_next(x);
    w->rows[2][1].cell[13] = (uint8_t)rule_next(x);
    for (uint32_t i = 0; i < 3; i++)
        w->arena[i] = (char)('a' + rule_next(x) % 26);
    rule_spoil(x, (uint8_t *)w->arena + 8, 6);
    rule_spoil(x, (uint8_t *)w->arena + 16, 15);
    rule_spoil_counts(w, x);
}

size_t rule_write(world_t *w, uint8_t *bytes, const char **fault)
{
    save_source_t s = world_get_source(w);
    uint8_t again[SAVE_ROOM];
    size_t size = save_size(&s);
    size_t len;

    *fault = nullptr;
    if (!size)
        return (*fault = "the source gives a size of 0", 0);
    if (save_write(&s, bytes, size - 1))
        *fault = "a write into size - 1 does not give 0";
    len = save_write(&s, bytes, SAVE_ROOM);
    if (!*fault && len != size)
        *fault = "save_size is not the length of save_write";
    if (!*fault && (save_write(&s, again, SAVE_ROOM) != len
        || memcmp(again, bytes, len)))
        *fault = "the write is not deterministic";
    return (len);
}

int rule_load(world_t *into, const save_load_config_t *c, save_result_t *r)
{
    save_target_t t = world_get_target(into);

    *r = (save_result_t){};
    return (save_load(&t, c, r));
}
