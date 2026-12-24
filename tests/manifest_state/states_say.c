/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdarg.h>

#include "states.h"

void states_put(states_log_t *log, const char *form, ...)
{
    va_list all;
    int len = 0;

    va_start(all, form);
    len = vsnprintf(log->text + log->len, STATES_LOG - log->len, form, all);
    va_end(all);
    if (len < 0 || (size_t)len >= STATES_LOG - log->len)
        states_fail("a log is full");
    else
        log->len += (size_t)len;
}

void states_put_value(states_log_t *log, const manifest_value_t *v)
{
    if (v->kind == MANIFEST_TEXT)
        states_put(log, "'%s'", v->text);
    if (v->kind == MANIFEST_WHOLE)
        states_put(log, "%lld", (long long)v->whole);
    if (v->kind == MANIFEST_REAL)
        states_put(log, "%a", v->real);
    if (v->kind == MANIFEST_FLAG)
        states_put(log, "%s", v->flag ? "true" : "false");
    if (v->kind == MANIFEST_TABLE)
        states_put(log, "{}");
    if (v->kind != MANIFEST_LIST)
        return;
    states_put(log, "[");
    for (uint32_t i = 0; i < v->count; i++) {
        states_put_value(log, &v->items[i]);
        states_put(log, ",");
    }
    states_put(log, "]");
}

void states_put_told(states_log_t *log, const manifest_told_t *told)
{
    states_put(log, "told %u ", told->kind);
    for (uint32_t i = 0; i < told->depth; i++)
        states_put(log, "%s%s", i ? "." : "", told->names[i]);
    if (told->value)
        states_put(log, " = ");
    if (told->value)
        states_put_value(log, told->value);
    states_put(log, " (%s)\n", told->why ? told->why : "");
}
