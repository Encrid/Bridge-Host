/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdarg.h>
#include <stdio.h>

#include "say.h"
#include "rules_config.h"

rules_heard_t *rules_heard(void)
{
    static rules_heard_t heard;

    return (&heard);
}

void rules_hear_clear(void)
{
    rules_heard()->used = 0;
    rules_heard()->text[0] = '\0';
}

static void hear(const char *format, va_list args)
{
    rules_heard_t *h = rules_heard();
    int n = vsnprintf(h->text + h->used, RULES_HEARD - h->used, format, args);

    if (n > 0 && h->used + (size_t)n < RULES_HEARD)
        h->used += (size_t)n;
}

void say_part(const char *format, ...)
{
    va_list args;

    va_start(args, format);
    hear(format, args);
    va_end(args);
}

void say(const char *format, ...)
{
    va_list args;

    va_start(args, format);
    hear(format, args);
    va_end(args);
}
