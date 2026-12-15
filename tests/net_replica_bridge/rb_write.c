/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "rb.h"

int rb_write(void *ud, const char *identity, const net_edit_t *edits,
    uint32_t count)
{
    return (bridge_write(ud, identity, (const bridge_edit_t *)edits, count));
}

int rb_spawn_at(void *ud, const uint64_t *ids, uint32_t count)
{
    return (bridge_spawn_at(ud, ids, count));
}

int rb_run(void *ud, [[maybe_unused]] uint64_t step,
    [[maybe_unused]] const void *input)
{
    return (bridge_run_phase(ud, "update") != 0);
}

static uint64_t nth_id(const bridge_table_row_t *rows, int tables,
    uint32_t k)
{
    for (int t = 0; t < tables; t++) {
        if (k < rows[t].rows)
            return (rows[t].ids[k]);
        k -= rows[t].rows;
    }
    return (0);
}

void rb_edit(rb_t *rb, uint32_t kind, uint32_t k, uint32_t n)
{
    bridge_table_row_t rows[RB_TABLES];
    const int tables = bridge_list_tables(rb->server.w, rows, RB_TABLES);
    bridge_edit_t edit = { (enum bridge_edit_kind)kind, 0, 0, &n };
    net_found_t found = {};

    if (rb_calls(rb->server.w).find_type(rb->server.w, "net:grow_t",
        &found) != 1)
        return;
    edit.type = found.index;
    edit.id = nth_id(rows, tables, k);
    if (edit.id && bridge_write(rb->server.w, RB_MODULE, &edit, 1))
        printf("edit refused\n");
}
