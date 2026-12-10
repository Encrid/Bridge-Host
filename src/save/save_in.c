/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "save.h"

const uint8_t *save_get(save_in_t *in, size_t len)
{
    const uint8_t *at = in->bytes + in->at;

    if (in->bad || len > in->len - in->at) {
        in->bad = true;
        return (nullptr);
    }
    in->at += len;
    return (at);
}

uint32_t save_get_u32(save_in_t *in)
{
    const uint8_t *at = save_get(in, sizeof(uint32_t));
    uint32_t value = 0;

    if (at)
        memcpy(&value, at, sizeof(value));
    return (value);
}

const char *save_get_name(save_in_t *in, uint32_t *len)
{
    *len = save_get_u32(in);
    if (*len > SAVE_NAME_MOST)
        in->bad = true;
    return ((const char *)save_get(in, *len));
}

int save_fail(save_load_t *l, const char *format, ...)
{
    va_list args;

    va_start(args, format);
    vsnprintf(l->r->why, sizeof(l->r->why), format, args);
    va_end(args);
    return (1);
}
