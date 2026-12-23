/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "rules.h"

static void header(gram_t *g, uint8_t count, uint64_t step)
{
    g->b[0] = 1;
    g->b[1] = 1;
    g->b[2] = count;
    g->b[3] = 0;
    put_u64(&g->b[4], step);
    g->len = STATE_HEADER;
}

void gram_entry(gram_t *g, uint64_t id, uint8_t base, int hp)
{
    uint8_t *at = &g->b[g->len];

    at[0] = ENTRY_STATE;
    put_u64(&at[1], id);
    at[9] = base;
    at[10] = 1;
    at[11] = 1;
    at[12] = (uint8_t)(hp * 2);
    g->len += 13;
}

void fault_of(gram_t *g, uint32_t f, uint64_t *x)
{
    static const fault_fn_t TABLE[] = { fault_short, fault_version,
        fault_kind, fault_empty, fault_zero, fault_past, fault_twice,
        fault_entry, fault_ends, fault_varint, fault_base, fault_mask,
        fault_range, fault_delta };
    draw_t d = {};

    d.step = 1 + pick(x, 100);
    d.index = 100 + pick(x, 16);
    d.id = (uint64_t)1 << 32 | d.index;
    d.extra = 1 + pick(x, 8);
    header(g, 1, d.step);
    gram_entry(g, d.id, 0, 1 + (int)pick(x, 60));
    TABLE[f < FAULTS ? f : FAULTS - 1](g, x, &d);
}
