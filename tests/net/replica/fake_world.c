/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "fake.h"

static int find_type(void *ud, const char *name, net_found_t *out)
{
    static const char *const NAMES[] = { "game:body", "game:mark",
        "game:loose", "game:big", "game:huge", "game:half" };
    static const uint32_t SIZES[] = { sizeof(body_t), sizeof(uint32_t),
        sizeof(uint32_t), 1U << 29, UINT32_MAX - 5, 1U << 31 };
    const fake_t *f = ud;

    if (f->fault == 1)
        return (-1);
    for (uint32_t i = 0; i < 6; i++)
        if (!strcmp(name, NAMES[i])) {
            *out = (net_found_t){ i, SIZES[i], i != 2, {} };
            return (1);
        }
    return (0);
}

static int64_t read_changes(void *ud, uint32_t since, net_changed_t *out,
    uint32_t max)
{
    const fake_t *f = ud;
    int64_t n = 0;
    uint32_t t = 0;
    uint32_t k = 0;

    for (uint32_t i = 0; i < 5; i++) {
        t = i < 2 ? 1 : 2;
        k = i < 2 ? i : i - 2;
        if (f->s.stamp[t] >= since && n++ < max)
            out[n - 1] = (net_changed_t){ t, k ? k - 1 : NET_CHANGED_ROWS };
    }
    return (f->fault == 6 ? -1 : n);
}

static int64_t list_tables(void *ud, net_table_t *out, uint32_t max)
{
    fake_t *f = ud;
    uint32_t rows[FAKE_TABLES] = {};
    const fake_entity_t *e = nullptr;
    int64_t n = 0;

    for (uint32_t i = 0; i < f->s.n; i++) {
        e = &f->s.e[i];
        f->ids[e->table][rows[e->table]] = e->id;
        f->bodies[e->table][rows[e->table]] = e->body;
        f->marks[e->table][rows[e->table]++] = e->mark;
    }
    for (uint32_t t = 1; t < FAKE_TABLES; t++)
        if ((rows[t] || f->s.stamp[t]) && n++ < max)
            out[n - 1] = (net_table_t){ t, rows[t],
                rows[t] ? f->ids[t] : nullptr, !rows[t], {} };
    return (f->fault == 3 ? -1 : n);
}

static int read_column(void *ud, uint32_t table, uint32_t type,
    net_column_t *out)
{
    const fake_t *f = ud;
    uint32_t rows = 0;

    for (uint32_t i = 0; i < f->s.n; i++)
        rows += f->s.e[i].table == table;
    if (f->fault == 4 || table >= FAKE_TABLES || type > 2)
        return (-1);
    if (type == 0)
        *out = (net_column_t){ f->bodies[table],
            f->fault == 11 || !rows ? f->ids[table] : nullptr, sizeof(body_t),
            rows - (f->fault == 12) };
    else if (type == 1 && table == 2)
        *out = (net_column_t){ f->marks[table], nullptr,
            f->fault == 5 ? 8 : sizeof(uint32_t), rows };
    else
        return (0);
    return (1);
}

net_world_t fake_world(fake_t *f)
{
    return ((net_world_t){ .read_tick = fake_read_tick,
        .take_image = fake_take_image, .take_delta = fake_take_delta,
        .checksum = fake_checksum, .apply = fake_apply,
        .find_type = find_type, .read_changes = read_changes,
        .list_tables = list_tables, .read_column = read_column,
        .spawn_at = fake_spawn_at, .write = fake_write, .run = fake_run,
        .ud = f });
}
