/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "ends.h"

static void take_load(ends_t *g, uint32_t at)
{
    ends_name_t *n = &g->names[g->last];

    n->file = at;
    n->runs = g->files[at].saw;
    g->files[at].gave = true;
    g->files[at].undone = false;
    g->files[at].unmet = !g->files[at].there && ends_is_shut(at);
    g->files[at].given = !memcmp(&n->runs, &g->files[at].has,
        sizeof(n->runs));
    if (n->runs.id != n->id)
        ends_fail("a load gets the bytes of another file");
    g->last = ENDS_NONE;
}

void say(const char *format, ...)
{
    ends_t *g = ends_get();
    char text[ENDS_PATH + 256] = "";
    const char *by = nullptr;
    const char *end = nullptr;
    va_list args;

    va_start(args);
    vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    end = strstr(text, ".wasm");
    by = strstr(text, " by p:");
    if (end && !strncmp(text, "missing: ", 9))
        g->files[end[-1] - '0'].told++;
    if (end && g->last != ENDS_NONE)
        take_load(g, (uint32_t)(end[-1] - '0'));
    else if (end && by && !strncmp(text, "replaced: ", 10)
        && ends_name_of(by + 4)->file != (uint32_t)(end[-1] - '0'))
        ends_fail("a reload replaces the module of another file");
}

ends_name_t *ends_name_of(const char *identity)
{
    return (&ends_get()->names[(uint32_t)(identity[2] - 'a') % ENDS_NAMES]);
}

uint32_t ends_id_of(const char *identity)
{
    return (1 + (uint32_t)(identity[2] - 'a')
        + ENDS_NAMES * (uint32_t)(identity[4] - '1'));
}

void say_part(const char *, ...)
{
}
