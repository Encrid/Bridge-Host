/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "replica.h"

static int check_column(const net_server_t *s, const net_table_t *t,
    uint32_t k, const rows_t *r)
{
    const net_column_t *col = &r->cols[k];

    if (col->bits)
        return (replica_fail(r->why, "table %u: type %u is a toggle, which "
            "the replication does not send", t->table, k));
    if (col->stride != s->s.kinds[k].layout.size)
        return (replica_fail(r->why, "table %u: type %u has a stride of %u, "
            "and its layout states %u", t->table, k, col->stride,
            s->s.kinds[k].layout.size));
    if (col->rows < t->rows)
        return (replica_fail(r->why, "table %u: type %u has %u rows, and the "
            "table has %u", t->table, k, col->rows, t->rows));
    return (0);
}

static int holds_all(const net_server_t *s, const net_table_t *t, rows_t *r)
{
    int got = 0;

    for (uint32_t k = 0; k < s->s.types; k++) {
        got = s->s.w.read_column(s->s.w.ud, t->table, s->s.kinds[k].index,
            &r->cols[k]);
        if (got < 0)
            return (replica_fail(r->why, "table %u: the world cannot read it",
                t->table));
        if (!got)
            return (0);
        if (check_column(s, t, k, r))
            return (NET_REFUSED);
    }
    return (1);
}

static bool copy_row(const net_server_t *s, const rows_t *r, uint32_t row,
    uint8_t *record)
{
    bool differs = false;
    uint32_t size = 0;
    const uint8_t *from = nullptr;

    for (uint32_t k = 0; k < s->s.types; k++) {
        size = s->s.kinds[k].layout.size;
        from = (const uint8_t *)r->cols[k].base + (size_t)row * size;
        if (memcmp(record + s->s.kinds[k].at, from, size)) {
            memcpy(record + s->s.kinds[k].at, from, size);
            differs = true;
        }
    }
    return (differs);
}

static int take_row(net_server_t *s, const rows_t *r, uint64_t id,
    uint32_t row)
{
    uint32_t slot = 0;
    spot_t *p = nullptr;

    if (!shape_slot(&s->s, id, &slot))
        return (replica_fail(r->why, "entity %llu, index %u and generation "
            "%u: the range holds %u entities from index %u, of a generation "
            "from 1 to %u", (unsigned long long)id, (uint32_t)id,
            (uint32_t)(id >> 32), s->s.count, s->s.first, UINT32_MAX - 1));
    p = &s->spots[slot];
    if ((p->id != id || r->changed)
        && (copy_row(s, r, row, s->now + (size_t)slot * s->s.record)
        || p->id != id))
        p->changed = s->step;
    p->id = id;
    p->seen = s->step;
    return (0);
}

int server_rows(net_server_t *s, const net_table_t *t, bool changed,
    char *why)
{
    rows_t r = { .why = why, .changed = changed };
    const int held = t->rows ? holds_all(s, t, &r) : 0;

    if (held != 1)
        return (held);
    for (uint32_t i = 0; i < t->rows; i++)
        if (take_row(s, &r, t->ids[i], i))
            return (NET_REFUSED);
    return (0);
}
