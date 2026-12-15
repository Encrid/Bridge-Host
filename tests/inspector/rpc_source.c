/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rpc_test.h"

static int list_modules(void *ud, bridge_module_info_t *out, int max)
{
    const bridge_module_info_t rows[] = {
        { "game", BRIDGE_RUNNING, 3, {} },
        { "physics", BRIDGE_STOPPED, 1, {} },
        { "ui \"main\"\\\n", BRIDGE_RUNNING, 1, {} }
    };
    int n = max < 3 ? max : 3;

    if (*(int *)ud % 3)
        return (-1);
    memcpy(out, rows, (size_t)n * sizeof(rows[0]));
    return (*(int *)ud == 3 ? max + 1 : n);
}

static int profile(void *ud, bridge_profile_row_t *out, int max)
{
    const bridge_profile_row_t rows[] = {
        { "update", 10, 1500 },
        { "render", 5, 2500 },
        { nullptr, 1, 0 }
    };
    int n = max < 3 ? max : 3;

    if (*(int *)ud % 3)
        return (-1);
    memcpy(out, rows, (size_t)n * sizeof(rows[0]));
    return (*(int *)ud == 3 ? max + 1 : n);
}

static int usage(void *ud, bridge_budget_t *used, bridge_budget_t *most)
{
    *used = (bridge_budget_t){ 12, 3, 4, 5, 6, 2, 0, 4096, 96, -1, 0, 7, 320,
        0 };
    *most = (bridge_budget_t){ 1000, 64, 64, 64, 256, 8, 0, 1 << 20, 1024,
        -1, -1, 512, 65536, -1 };
    return (*(int *)ud == 2 ? -1 : 0);
}

static int module_usage(void *ud, bridge_module_usage_row_t *out, int max)
{
    const bridge_module_usage_row_t rows[] = {
        { "game", 4096, 2, 1, 10, 3, 5, 0 },
        { "physics", 512, 1, 0, 2, 1, 1, 0 }
    };
    int n = max < 2 ? max : 2;

    if (*(int *)ud == 1)
        return (-1);
    memcpy(out, rows, (size_t)n * sizeof(rows[0]));
    return (*(int *)ud == 3 ? max + 1 : n);
}

inspector_source_t rpc_get_source(int *refuse, const char *kind)
{
    inspector_source_t s = { .list_modules = list_modules, .profile = profile,
        .usage = usage, .module_usage = module_usage, .ud = refuse };

    if (!strcmp(kind, "none"))
        s = (inspector_source_t){ .ud = refuse };
    if (!strcmp(kind, "nomodules"))
        s.module_usage = nullptr;
    return (s);
}
