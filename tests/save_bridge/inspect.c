/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "bridge.h"
#include "bridge_host_inspector.h"

static int list_modules(void *ud, bridge_module_info_t *out, int max)
{
    return (bridge_list_modules(ud, out, max));
}

static int profile(void *ud, bridge_profile_row_t *out, int max)
{
    return (bridge_profile(ud, out, max));
}

static int module_usage(void *ud, bridge_module_usage_row_t *out, int max)
{
    return (bridge_module_usage(ud, out, max));
}

static void answer(bridge_world_t *w, const char *const *requests,
    uint32_t count)
{
    save_reads_t r = bridge_save_reads(w);
    save_writes_t wr = bridge_save_writes(w, BRIDGE_SAVE_OWNER);
    inspector_source_t s = { list_modules, profile, bridge_save_usage,
        module_usage, r.count_types, r.describe, r.list_tables,
        r.table_types, r.read_column, r.read_cells, r.read_list,
        bridge_save_messages, wr.write, wr.spawn, bridge_save_systems,
        bridge_save_terms, bridge_save_after, w };
    inspector_config_t c = { &s, 256, 64, 0, 0, 0, 0, wr.identity };
    char why[INSPECTOR_WHY_MOST] = "";
    inspector_t *in = inspector_open(&c, why);
    const char *out = nullptr;
    size_t len = 0;

    if (!in)
        printf("open: %s\n", why);
    for (uint32_t i = 0; in && i < count; i++) {
        len = inspector_answer(in, requests[i], strlen(requests[i]), &out);
        printf("answer: %.*s\n", (int)len, out ? out : "");
    }
    inspector_close(in);
}

int bridge_save_inspect(bridge_save_t *b)
{
    bridge_world_t *w = bridge_save_open(b, b->from);

    if (!w)
        return (1);
    if (bridge_save_fill(w))
        answer(w, b->losses, b->loss_count);
    (void)bridge_destroy(w);
    return (0);
}
