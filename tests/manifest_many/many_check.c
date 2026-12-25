/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "many.h"

static bool is_name(const char *got, uint32_t at)
{
    char name[MANY_WORD] = "";
    uint32_t len = 0;

    many_get_name(name, at);
    while (name[len] && got[len] == name[len])
        len++;
    return (!name[len] && !got[len]);
}

static const char *check_settings(const bridge_module_config_t *cfg)
{
    const many_t *g = many_get();
    const bridge_setting_t *set = cfg->settings;
    bool good = cfg->setting_count == g->count && g->told == g->twice;

    for (uint32_t i = g->twice; good && i < g->count; i++)
        good = set[i].kind == BRIDGE_INT && set[i].v.i == g->value[i]
            && is_name(set[i].key, i);
    return (good ? nullptr : "a setting has another place or value");
}

static const char *check_names(const bridge_module_config_t *cfg)
{
    const uint32_t due = (many_get()->reads + 1) / 2;
    bool good = cfg->read_count == due;

    for (uint32_t i = 0; good && i < due; i++)
        good = is_name(cfg->read[i], i);
    return (good ? nullptr : "a name of a list is not there 1 time");
}

static const char *check_work(many_t *g)
{
    const uint64_t size = g->size + g->settings_len + g->list_len;
    uint64_t most = 8 * size;

    g->reach[REACH_SETTINGS] += g->count > 1'000;
    g->reach[REACH_NAMES] += g->reads > 1'000;
    g->reach[REACH_TWICE] += g->twice;
    g->reach[REACH_SMALL] += g->count && g->count < 16;
    for (uint64_t left = size; left > 1; left /= 2)
        most += 8 * size;
    if (g->mutant)
        most = size;
    return (g->work <= most ? nullptr
        : "the state reads its words more often than a sort does");
}

const char *many_check(void)
{
    many_t *g = many_get();
    const manifest_host_t host = many_host();
    const manifest_t who = { .identity = g->words, .backend = "wasm",
        .config = "none", .settings = g->settings, .size = g->size };
    manifest_made_t made = {};
    const manifest_module_t m = { &host, &who, nullptr, 0, &made };
    bridge_module_config_t cfg = {};
    const char *why = nullptr;

    g->told = 0;
    g->work = 0;
    (void)manifest_state(&m, &cfg);
    why = check_settings(&cfg);
    why = why ? why : check_names(&cfg);
    why = why ? why : check_work(g);
    why = why ? why : many_check_lost(&m);
    manifest_free(&made);
    return (why);
}
