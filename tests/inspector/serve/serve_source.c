/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "serve_test.h"

static int list_modules(void *ud, bridge_module_info_t *out, int max)
{
    static const char name[] = "a module with a long name, to make an "
        "answer that passes what the system takes in one write";
    int n = *(int *)ud < max ? *(int *)ud : max;

    for (int i = 0; i < n; i++)
        out[i] = (bridge_module_info_t){ i ? name : "game", BRIDGE_RUNNING, 1,
            {} };
    return (*(int *)ud);
}

inspector_source_t serve_get_source(int *rows)
{
    return ((inspector_source_t){ .list_modules = list_modules, .ud = rows });
}
