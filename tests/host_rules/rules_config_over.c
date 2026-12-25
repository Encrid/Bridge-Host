/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "rules_config.h"

static void visit(const rules_graph_t *g, uint32_t at, bool *seen,
    uint32_t *by)
{
    for (uint32_t l = 0; l < g->links; l++) {
        if (g->from[l] != at || seen[g->into[l]])
            continue;
        seen[g->into[l]] = true;
        *by = at;
        visit(g, g->into[l], seen, by);
    }
}

const char *rules_check_over(const rules_graph_t *g)
{
    bool seen[RULES_FILES + 1] = {};
    char want[64];
    uint32_t by = 0;

    visit(g, 0, seen, &by);
    snprintf(want, sizeof(want), "_p%u.toml:1: presets: more than 256 "
        "files\n", by);
    if (!strstr(rules_heard()->text, want))
        return ("the file that names 1 file too many is not told");
    printf("%s", rules_heard()->text);
    return (nullptr);
}
