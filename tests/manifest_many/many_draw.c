/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdarg.h>
#include <stdio.h>

#include "many.h"

[[gnu::format(printf, 1, 2)]]
static void put(const char *format, ...)
{
    many_t *g = many_get();
    va_list args;

    va_start(args);
    g->size += (size_t)vsnprintf(g->words + g->size, MANY_WORDS - g->size,
        format, args) + 1;
    va_end(args);
}

static void add_name(many_t *g, uint32_t at)
{
    char name[MANY_WORD] = "";

    many_get_name(name, at);
    g->settings_len += (size_t)snprintf(g->settings + g->settings_len,
        MANY_WORD, "%s ", name);
}

static void put_settings(many_t *g)
{
    char name[MANY_WORD] = "";

    while (g->count < MANY_NAMES
        && g->size + g->settings_len + 4 * MANY_WORD < g->most) {
        many_get_name(name, g->count);
        g->value[g->count] = many_pick(1'000);
        put("config.%s=%u", name, g->value[g->count]);
        add_name(g, g->count++);
        if (many_pick(4))
            continue;
        add_name(g, many_pick(g->count));
        g->reach[REACH_REPEATED]++;
    }
}

void many_draw(void)
{
    many_t *g = many_get();
    char name[MANY_WORD] = "";

    g->count = 0;
    g->size = 0;
    g->settings_len = 0;
    g->settings[0] = '\0';
    g->prefix = many_pick(16);
    g->equal = many_pick(2);
    put("m:any@1");
    if (!g->lists)
        put_settings(g);
    g->twice = g->count && many_pick(2);
    g->reach[REACH_EQUAL] += g->count && g->equal;
    many_get_name(name, 0);
    if (g->twice)
        put("config.%s=1", name);
    g->reads = g->lists ? (uint32_t)(g->most / (g->prefix + 8)) : 0;
    g->list_len = g->reads * (g->prefix + 8UL);
    put("read=[]");
}
