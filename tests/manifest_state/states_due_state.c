/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "states.h"

static int64_t get_number(const states_key_t *k, const manifest_value_t *v)
{
    if (v->kind == MANIFEST_FLAG)
        return (v->flag ? 1 : 2);
    if (k->check == MANIFEST_CHECK_ERROR)
        return (!strcmp(v->text, "fail") ? BRIDGE_FAIL : BRIDGE_SKIP);
    return (v->kind == MANIFEST_WHOLE ? v->whole : k->none);
}

static bool put_numbers(void)
{
    states_t *g = states_get();
    int64_t n[STATES_NUMBERS] = {};
    states_found_t f = {};
    bool all = true;

    for (uint32_t i = 0; i < STATES_NUMBERS; i++) {
        f = states_due_find(states_key(i)->name, states_key(i)->check);
        all = all && f.value;
        n[i] = f.value ? get_number(states_key(i), f.value) : 0;
    }
    states_put_numbers(&g->config, n);
    return (all);
}

static void put_who(void)
{
    states_t *g = states_get();
    const char *text = "";

    (void)states_count_words("abi", &text);
    states_put(&g->config, "%s %s", g->words[0], text);
    text = "";
    (void)states_count_words("config", &text);
    states_put(&g->config, " '%s'", text);
    (void)states_count_words("pinned", &text);
    states_put(&g->config, " %d", strcmp(text, "true") ? 2 : 1);
    (void)states_count_words("reloadable", &text);
    states_put(&g->config, " %d\n", strcmp(text, "true") ? 2 : 1);
}

bool states_due(void)
{
    bool all = states_due_words();

    put_who();
    all = put_numbers() && all;
    for (uint32_t i = STATES_NUMBERS; i < STATES_LISTS; i++)
        all = states_due_names(i) && all;
    all = states_due_phases() && all;
    return (states_due_settings() && all);
}
