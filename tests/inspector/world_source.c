/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <math.h>
#include <string.h>

#include "world_fake.h"

static const fake_body_t BODIES[] = {
    { true, 'k', -5, 250, -300, 60000, -70000, 4000000000U, INT64_MIN,
        UINT64_MAX, 1.5F, {}, 0.1, 2, 5, { { 0, 9 }, { 0, 1 } },
        { 1.25F, -0.5F }, "hero", { -1, 2 }, {}, 7, 0, UINT64_MAX },
    { false, '"', 0, 0, 0, 0, 0, 0, 0, 0, 0.1F, {}, 1e300, 7, 0x13,
        { { 0, 2 }, { 0, 0 } }, { 0.0F, 0.0F },
        { 'a', 'b', 'c', 'd', 'e', 'f' }, { 0, 0 }, {}, 0, 0, 0 },
    { false, 'z', 0, 0, 0, 0, 0, 0, 0, 0, NAN, {}, INFINITY, -1, 8,
        { { 0, 0 }, { 0, 0 } }, { 0.0F, 0.0F }, "", { 0, 0 }, {}, 0, 0, 0 }
};
static const uint8_t LIT[] = { 1, 2, 3 };
static const uint64_t LIT_BITS[] = { 5 };
static const float VECS[] = { 3.0F, 4.0F };
static const uint64_t LOOPS[1] = {};
static const uint64_t IDS_ONE[] = { 5, 7, 8 };
static const uint64_t IDS_TWO[] = { 9 };
static const uint8_t ZONES[3][36] = {};
static const fake_column_t COLUMNS[] = {
    { 1, 0, BODIES, nullptr, sizeof(fake_body_t), 0 },
    { 1, 3, LIT, LIT_BITS, 1, 0 },
    { 2, 1, nullptr, nullptr, 0, 0 },
    { 2, 7, VECS, nullptr, 8, 0 },
    { 2, 4, LOOPS, nullptr, 8, 0 },
    { 1, 9, ZONES, nullptr, 36, 0 }
};

static int64_t describe(void *ud, const char *name, uint32_t index,
    bridge_buffer_t out)
{
    alignas(8) static uint8_t room[FAKE_ROOM];
    int fault = *(int *)ud;
    const fake_type_t *t = fake_find(name, index, fault);
    uint32_t size = t ? fake_build(t, fault, room) : 0;

    if (fault == FAKE_DESCRIBE)
        return (-1);
    if (size <= out.len)
        memcpy(out.at, room, size);
    return (fault == FAKE_SIZE_CHANGE && out.len ? size + 8 : size);
}

static int list_tables(void *ud, bridge_table_row_t *out, int max)
{
    int fault = *(int *)ud;
    const bridge_table_row_t rows[] = { { 1, 3, IDS_ONE, 0, {} },
        { 2, 1, IDS_TWO, 0, {} }, { 3, 0, nullptr, 1, {} } };
    const bridge_table_row_t huge[] = { { 1, UINT32_MAX, IDS_ONE, 0, {} },
        { 2, UINT32_MAX, IDS_ONE, 0, {} } };
    int all = 2 + (fault == FAKE_KEPT);
    int n = max < all ? max : all;

    if (fault == FAKE_TABLES)
        return (-1);
    memcpy(out, fault == FAKE_HUGE ? huge : rows, (size_t)n * sizeof(*out));
    return (fault == FAKE_TABLES_MANY ? max + 1 : all);
}

static int table_types(void *ud, uint32_t table, uint32_t *out, int max)
{
    int fault = *(int *)ud;
    const uint32_t one[] = { 0, 3, 9 };
    const uint32_t two[] = { 1, 7, fault == FAKE_LOOP ? 4 : 12 };
    int n = table == 3 ? 1 : table == 1 ? 3 : 2 + (fault == FAKE_LOOP
        || fault == FAKE_TABLE_TYPE_UNKNOWN);

    if (fault == FAKE_TABLE_TYPES)
        return (-1);
    n = n < max ? n : max;
    memcpy(out, table == 1 ? one : two, (size_t)n * sizeof(*out));
    return (fault == FAKE_TYPES_MANY ? max + 1 : n);
}

static int read_column(void *ud, uint32_t table, uint32_t type,
    bridge_column_t *out)
{
    const fake_column_t *c = COLUMNS;

    for (size_t i = 0; i < sizeof(COLUMNS) / sizeof(*c); i++, c++) {
        if (c->table == table && c->type == type
            && *(int *)ud != FAKE_COLUMN) {
            *out = (bridge_column_t){ *(int *)ud == FAKE_COLUMN_EMPTY
                ? nullptr : c->base, c->bits, c->stride, 3 };
            return (1);
        }
    }
    return (0);
}

void fake_add_world(inspector_source_t *s)
{
    s->count_types = fake_count_types;
    s->describe = describe;
    s->list_tables = list_tables;
    s->table_types = table_types;
    s->read_column = read_column;
    s->read_cells = fake_read_cells;
    s->read_list = fake_read_list;
    s->read_messages = fake_read_messages;
    s->write = *(int *)s->ud == FAKE_NO_WRITE ? nullptr : fake_write;
    s->read_value = *(int *)s->ud == FAKE_NO_READ_VALUE ? nullptr
        : fake_read_value;
    fake_source(s);
    fake_add_systems(s);
    fake_add_changes(s);
}
