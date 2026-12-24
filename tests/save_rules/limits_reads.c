/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "limits.h"

static int count_types(void *)
{
    return (1);
}

static int64_t describe(void *ud, const char *, uint32_t, bridge_buffer_t out)
{
    const limit_t *l = ud;

    if (out.at)
        memcpy(out.at, l->set[0].at, l->set[0].len);
    return ((int64_t)l->set[0].len);
}

static int list_tables(void *ud, bridge_table_row_t *out, int most)
{
    static const uint64_t IDS[LIMIT_IDS];
    const limit_t *l = ud;

    for (uint32_t t = 0; out && t < l->row_types && t < (uint32_t)most; t++)
        out[t] = (bridge_table_row_t){ t, l->rows[t], IDS, 0, {} };
    return ((int)l->row_types);
}

static int table_types(void *, uint32_t, uint32_t *out, int)
{
    if (out)
        *out = 0;
    return (1);
}

save_reads_t limit_get_reads(void)
{
    save_reads_t r = { .ud = limit_get() };

    r.count_types = count_types;
    r.describe = describe;
    r.list_tables = list_tables;
    r.table_types = table_types;
    r.read_column = limit_read_column;
    return (r);
}
