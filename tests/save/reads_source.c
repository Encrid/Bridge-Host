/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "reads.h"

static const fake_body_t BODIES[] = {
    { -5, { 1.5F, 2.5F }, 2, 0xEE, 0x0102, { 0, 4 }, { { 4, 2 }, { 0, 0 } },
        { 1, 2, 3, 4 }, true, {} },
    { 7, { 0, 0 }, 255, 0xEE, 0xFFFF, { 0, 0 }, { { 0, 0 }, { 0, 0 } },
        { 0, 0, 0, 0 }, false, {} }
};
static const uint8_t LIT[] = { 1, 2 };
static const uint64_t LIT_BITS[] = { 1 };
static const uint64_t ALL_ON[] = { 3 };
static const float VECS[] = { 3.0F, 4.0F };
static const uint64_t IDS_ONE[] = { 5, 7 };
static const uint64_t IDS_TWO[] = { 9 };

static int64_t describe(void *ud, const char *name, uint32_t index,
    bridge_buffer_t out)
{
    alignas(8) static uint8_t room[FAKE_ROOM];
    fake_t *f = ud;
    uint32_t size = 0;

    f->describes++;
    size = name ? 0 : fake_build(f, index, room);
    if (f->fault == FAKE_DESCRIBE)
        return (-1);
    if (size <= out.len)
        memcpy(out.at, room, size);
    return (f->fault == FAKE_SIZE_CHANGE && out.len ? size + 8 : size);
}

static int list_tables(void *ud, bridge_table_row_t *out, int max)
{
    int fault = ((fake_t *)ud)->fault;
    const bridge_table_row_t rows[] = { { 1, 2, IDS_ONE, 0, {} },
        { 2, 1, IDS_TWO, 0, {} }, { 3, 0, nullptr, 1, {} } };
    const bridge_table_row_t huge[] = { { 1, (1U << 31) + 1, IDS_ONE, 0,
        {} }, { 2, (1U << 31) + 1, IDS_TWO, 0, {} } };

    if (fault == FAKE_TABLES)
        return (-1);
    if (out)
        memcpy(out, fault == FAKE_HUGE ? huge : rows, (size_t)max
            * sizeof(*out));
    return (fault == FAKE_TABLES_CHANGE && out ? 1
        : 2 + (fault == FAKE_KEPT));
}

static int table_types(void *ud, uint32_t table, uint32_t *out, int max)
{
    int fault = ((fake_t *)ud)->fault;
    int calls = ((fake_t *)ud)->types += out && table == 1;
    const uint32_t one[] = { 0, fault == FAKE_TYPES_TWICE && calls > 1 ? 0
        : 3 };
    const uint32_t two[] = { 1, 6 };
    const uint32_t past[] = { 1, 20 };
    const uint32_t *other = fault == FAKE_TYPE_PAST ? past : two;

    if (fault == FAKE_TABLE_TYPES)
        return (-1);
    if (out)
        memcpy(out, table == 1 ? one : other, (size_t)max * sizeof(*out));
    return (fault == FAKE_TYPES_CHANGE && out ? 1 : 2);
}

static int read_column(void *ud, uint32_t table, uint32_t type,
    bridge_column_t *out)
{
    const bridge_column_t columns[] = {
        { BODIES, nullptr, sizeof(fake_body_t), 2 },
        { LIT, LIT_BITS, 1, 2 }, { nullptr, nullptr, 0, 1 },
        { VECS, nullptr, 8, 1 }, { nullptr, ALL_ON, 0, 0 },
        { nullptr, ALL_ON, 0, 0 } };

    if (((fake_t *)ud)->fault == FAKE_COLUMN)
        return (0);
    *out = columns[(table - 1) * 2 + (type == 3 || type == 6)];
    if (out->bits && ((fake_t *)ud)->fault == FAKE_ALL_ON)
        out->bits = ALL_ON;
    return (1);
}

save_reads_t fake_get_reads(fake_t *f)
{
    return ((save_reads_t){ fake_count_types, describe, list_tables,
        table_types, read_column, fake_read_cells, fake_read_list, f });
}
