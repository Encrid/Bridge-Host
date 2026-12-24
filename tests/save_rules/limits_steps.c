/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "limits.h"
#include "rules_save.h"

static uint64_t count_steps(const limit_paths_t *p, uint32_t type)
{
    uint64_t steps = p->leaf;

    for (uint32_t t = p->types - 1; t > type; t--)
        steps = p->wide * (1 + p->find + steps);
    return (steps);
}

static void add_top(const limit_paths_t *p, bool deep)
{
    const uint32_t last = p->types - 1;
    uint64_t left = p->steps;

    for (uint32_t t = 1; t <= last; t++)
        for (; left >= 1 + p->find + count_steps(p, t);
            left -= 1 + p->find + count_steps(p, t))
            limit_add(0, BRIDGE_FIELD_STRUCT, 0, 0)->type =
                limit_name(deep ? t : last);
    for (; left; left--)
        limit_add(0, BRIDGE_FIELD_UINT8, 0, 0);
}

static void describe_paths(const limit_paths_t *p, bool deep)
{
    const uint32_t last = p->types - 1;

    limit_clear(p->types);
    limit_lengthen(p->len);
    limit_get()->row_types = p->roots;
    for (uint32_t t = 0; t <= last; t++)
        limit_get()->types[t].size = 8;
    for (uint32_t f = 0; f < p->leaf; f++)
        limit_add(last, BRIDGE_FIELD_UINT8, 0, 0);
    for (uint32_t t = 1; t < last; t++)
        for (uint32_t f = 0; f < p->wide; f++)
            limit_add(t, BRIDGE_FIELD_STRUCT, 0, 0)->type =
                limit_name(deep ? t + 1 : last);
    add_top(p, deep);
    limit_describe(p->types);
}

static size_t forge_paths(const limit_paths_t *p, uint8_t *bytes, size_t room)
{
    const save_source_t s = limit_get_source();
    const bridge_buffer_t *b = limit_get()->set;
    size_t len = 0;
    size_t at = 0;

    describe_paths(p, false);
    len = save_write(&s, bytes, room);
    describe_paths(p, true);
    for (uint32_t r = 0; len && r < p->roots; r++) {
        at = limit_find_set(bytes, r) + sizeof(uint32_t);
        for (uint32_t t = 0; t < p->types; t++) {
            at += sizeof(uint32_t);
            memcpy(bytes + at, b[t].at, b[t].len);
            at += b[t].len;
        }
    }
    if (len)
        limit_seal(bytes, len);
    return (len);
}

const char *seed_paths(uint64_t x, bool mutant)
{
    static uint8_t bytes[LIMIT_FILE];
    const bool many = rule_reach()->index % 2;
    const bool wide_name = rule_reach()->index / 2 % 2;
    limit_paths_t p = { 5 + (uint32_t)(rule_next(&x) % 4), 2,
        1 + (uint32_t)(rule_next(&x) % LIMIT_FIELDS), limit_draw_roots(),
        3 + (uint32_t)(rule_next(&x) % 32) + (wide_name ? 64 : 0), 0, 0 };
    size_t len = 0;

    p.find = p.types * (1 + p.len / 64);
    p.steps = limit_share(p.roots, many);
    while (count_steps(&p, 1) * p.wide < p.steps)
        p.wide++;
    len = forge_paths(&p, bytes, sizeof(bytes));
    rule_reach()->counts[many]++;
    if (!len || limit_is_taken() != (!many != mutant))
        return ("the types of a save are not refused for their many steps");
    if (limit_loads(bytes, len) == many)
        return ("the types of a load are not refused for their many steps");
    return (nullptr);
}
