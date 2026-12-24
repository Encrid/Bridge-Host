/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "states.h"

static void put_one(states_log_t *log, const manifest_value_t *v,
    const char *path)
{
    if (v->kind == MANIFEST_FLAG)
        states_put(log, " 1 %d", v->flag);
    if (v->kind == MANIFEST_WHOLE)
        states_put(log, " 2 %lld", (long long)v->whole);
    if (v->kind == MANIFEST_REAL)
        states_put(log, " 3 %a", v->real);
    if (v->kind == MANIFEST_TEXT)
        states_put(log, " 4 '%s'", path ? path : v->text);
    if (v->kind == MANIFEST_LIST)
        states_put(log, " 5");
}

static bool take(const char *name)
{
    states_t *g = states_get();
    char full[STATES_WORD] = "";
    states_found_t f = {};

    snprintf(full, sizeof(full), "config.%s", name);
    f = states_due_find(full, MANIFEST_CHECK_SETTING);
    if (!f.value)
        return (false);
    states_put(&g->config, "setting %s", name);
    put_one(&g->config, f.value, f.text);
    for (uint32_t i = 0; i < f.value->count; i++)
        put_one(&g->config, &f.value->items[i], nullptr);
    states_put(&g->config, "\n");
    g->reach[REACH_LIST] += f.value->count > 0;
    g->reach[REACH_PATH] += f.text != nullptr;
    return (true);
}

bool states_due_settings(void)
{
    states_t *g = states_get();
    const states_entry_t *e = &g->entries[STATES_LISTS];
    const char *names[STATES_SETTINGS] = {};
    uint32_t count = 0;
    bool all = !g->undeclared || g->undeclared == 3;

    for (uint32_t i = 0; i < STATES_SETTINGS; i++)
        if (e[i].name[0])
            names[count++] = e[i].name + 7;
    states_put_names(&g->due, names, count);
    for (uint32_t i = 0; i < count; i++)
        all = take(names[i]) && all;
    return (all);
}
