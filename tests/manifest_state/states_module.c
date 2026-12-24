/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "states.h"

states_entry_t *states_find_entry(const char *name)
{
    states_t *g = states_get();

    for (uint32_t i = 0; i < STATES_ENTRIES; i++)
        if (g->entries[i].name[0] && !strcmp(g->entries[i].name, name))
            return (&g->entries[i]);
    return (nullptr);
}

static void draw_entry(states_entry_t *e, enum manifest_check check)
{
    const bool bad = states_get()->spoilt && !states_pick(8);
    const bool split = check == MANIFEST_CHECK_SPLIT && states_pick(2);

    e->check = check;
    e->host = states_pick(2);
    e->own_count = e->host || bad ? states_pick(3) : !split;
    if (bad)
        e->host = -(int)states_pick(2);
    states_draw_fit(&e->stated, check);
    if (e->host || bad)
        states_draw_value(&e->own, 0);
    else
        states_draw_fit(&e->own, check);
    if (check == MANIFEST_CHECK_SETTING && !states_pick(3))
        snprintf(e->path, sizeof(e->path), "/p%u", states_pick(100));
}

static void draw_names(void)
{
    static const char *const NAMES[] = { "a", "ab", "b", "a.b", "scratch",
        "abc" };
    states_t *g = states_get();
    states_entry_t *e = &g->entries[STATES_LISTS];
    char name[STATES_WORD] = "";

    g->setting_count = states_pick(STATES_SETTINGS + 1);
    g->phase_count = states_pick(STATES_PHASES + 1);
    for (uint32_t i = 0; i < g->setting_count; i++, e++) {
        snprintf(name, sizeof(name), "config.%s", NAMES[states_pick(6)]);
        if (!states_find_entry(name))
            strcpy(e->name, name);
        if (e->name[0])
            draw_entry(e, MANIFEST_CHECK_SETTING);
    }
}

void states_draw_module(void)
{
    states_t *g = states_get();
    states_entry_t *e = &g->entries[STATES_ENTRIES - STATES_PHASES];

    memset(g->entries, 0, sizeof(g->entries));
    g->spoilt = !states_pick(3);
    for (uint32_t i = 0; i < STATES_LISTS; i++) {
        strcpy(g->entries[i].name, states_key(i)->name);
        draw_entry(&g->entries[i], states_key(i)->check);
    }
    draw_names();
    for (uint32_t i = 0; i < g->phase_count; i++, e++) {
        snprintf(e->name, sizeof(e->name), "phases.p%u", i);
        draw_entry(e, MANIFEST_CHECK_TEXT);
        e->host = g->spoilt && !states_pick(6) ? -(int)states_pick(2) : 1;
        e->own_count = states_pick(2);
    }
    g->undeclared = g->spoilt && !states_pick(6) ? 1 + states_pick(3) : 0;
}

void states_free_module(void)
{
    states_t *g = states_get();

    for (uint32_t i = 0; i < STATES_ENTRIES; i++) {
        manifest_free_value(&g->entries[i].stated);
        manifest_free_value(&g->entries[i].own);
    }
}
