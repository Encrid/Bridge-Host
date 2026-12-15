/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "rb.h"

static void show_table(const rb_t *rb, bridge_world_t *w,
    const bridge_table_row_t *t, const char *who)
{
    bridge_column_t col = {};
    net_found_t found = {};
    uint32_t n = 0;
    uint32_t index = 0;

    if (rb_calls(w).find_type(w, "net:grow_t", &found) != 1
        || bridge_read_column(w, t->table, found.index, &col) != 1)
        return;
    for (uint32_t r = 0; r < t->rows; r++) {
        memcpy(&n, (const uint8_t *)col.base + (size_t)r * col.stride,
            sizeof(n));
        index = (uint32_t)t->ids[r];
        printf("%s: %u.%u n %u, %s\n", who, index,
            (uint32_t)(t->ids[r] >> 32), n, index >= rb->first
            && index < rb->first + RB_COUNT ? "in the range"
            : "outside the range");
    }
}

void rb_show(const rb_t *rb, bridge_world_t *w, const char *who)
{
    bridge_table_row_t rows[RB_TABLES];
    const int tables = bridge_list_tables(w, rows, RB_TABLES);

    if (tables <= 0)
        printf("%s: none\n", who);
    for (int t = 0; t < tables; t++)
        show_table(rb, w, &rows[t], who);
}

void rb_close(rb_t *rb)
{
    net_chain_close(rb->chain);
    net_client_close(rb->c);
    net_server_close(rb->s);
    if (rb->client.w)
        (void)bridge_destroy(rb->client.w);
    if (rb->server.w)
        (void)bridge_destroy(rb->server.w);
}
