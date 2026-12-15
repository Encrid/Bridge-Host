/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "replica.h"

static const char *judge(int got, const net_found_t *f, uint32_t size)
{
    if (got < 0)
        return ("the world cannot read its types");
    if (!got)
        return ("it is not a type of the world");
    if (!f->table)
        return ("the world keeps it out of the tables");
    if (f->size != size)
        return ("its size differs from the size of its layout");
    return (nullptr);
}

static bool take_type(shape_t *s, uint32_t i, const net_type_t *t,
    char *why)
{
    char inner[NET_WHY_MOST] = "";
    net_found_t found = {};
    const char *fault = nullptr;

    if (!t->name || net_layout_check(&t->layout, inner)) {
        snprintf(why, NET_WHY_MOST, "type %u: %s", i,
            t->name ? inner : "it has no name");
        return (false);
    }
    fault = judge(s->w.find_type(s->w.ud, t->name, &found), &found,
        t->layout.size);
    if (fault)
        snprintf(why, NET_WHY_MOST, "type %u, %s: %s", i, t->name, fault);
    memcpy(s->fields[i], t->layout.fields,
        t->layout.count * sizeof(net_field_t));
    s->kinds[i] = (kind_t){ { s->fields[i], t->layout.count,
        t->layout.size }, found.index, 0 };
    return (!fault);
}

bool shape_types(shape_t *s, const net_replica_config_t *c, char *why)
{
    uint64_t record = 0;
    uint64_t most = 1 + sizeof(uint64_t) + 2 * VARINT_MOST;

    for (uint32_t i = 0; i < c->type_count; i++) {
        if (!take_type(s, i, &c->types[i], why))
            return (false);
        s->kinds[i].at = (uint32_t)record;
        record += (c->types[i].layout.size + 7ULL) & ~7ULL;
        most += net_delta_most(&s->kinds[i].layout);
        if (record > UINT32_MAX) {
            snprintf(why, NET_WHY_MOST, "the types take more than %llu "
                "bytes", (unsigned long long)UINT32_MAX);
            return (false);
        }
    }
    s->types = c->type_count;
    s->record = (uint32_t)record;
    s->entry_most = most;
    return (true);
}

bool shape_budget(const shape_t *s, uint32_t budget, char *why)
{
    if (budget >= STATE_HEADER + s->entry_most)
        return (true);
    snprintf(why, NET_WHY_MOST, "budget is %u: the largest entry needs %llu "
        "bytes with its header", budget,
        (unsigned long long)(STATE_HEADER + s->entry_most));
    return (false);
}
