/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdarg.h>

#include "edges.h"

edges_t *edges_get(void)
{
    static edges_t edges;

    return (&edges);
}

uint32_t edges_pick(uint32_t below)
{
    uint64_t *x = &edges_get()->x;

    *x ^= *x << 13;
    *x ^= *x >> 7;
    *x ^= *x << 17;
    return ((uint32_t)((*x >> 11) % below));
}

void say(const char *format, ...)
{
    edges_t *g = edges_get();
    va_list args;

    va_start(args);
    vsnprintf(g->text, sizeof(g->text), format, args);
    va_end(args);
}

os_folder_t *os_folder_open(const char *)
{
    return (nullptr);
}

int os_folder_set(const char *folder)
{
    edges_t *g = edges_get();

    snprintf(g->entered, sizeof(g->entered), "%s", folder);
    return (g->refuses || folder[strlen(folder) - 1] == '\\');
}
