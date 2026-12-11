/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "save.h"

static bool push(save_flat_t *fl, const char *text, uint32_t len)
{
    if (len > SAVE_NAME_MOST - fl->len)
        return (save_world_fail(fl->w, "a path passes 255 bytes"));
    memcpy(fl->path + fl->len, text, len);
    fl->len += len;
    fl->path[fl->len] = '\0';
    return (true);
}

static bool add_items(save_flat_t *fl, const bridge_field_t *f,
    const bridge_description_t *sub)
{
    uint64_t base = fl->base;
    uint32_t len = fl->len;
    char index[16] = "";
    bool good = true;

    for (uint32_t i = 0; good && i < (f->count ? f->count : 1); i++) {
        snprintf(index, sizeof(index), f->count ? "[%u]." : ".", i);
        fl->base = base + f->offset + (uint64_t)i * sub->declaration.size;
        if (fl->base + sub->declaration.size > fl->size)
            good = save_world_fail(fl->w, SAVE_BAD);
        fl->depth++;
        good = good && push(fl, index, (uint32_t)strlen(index))
            && save_flatten(fl, sub);
        fl->depth--;
        fl->len = len;
        fl->path[len] = '\0';
    }
    fl->base = base;
    return (good);
}

static bool add_struct(save_flat_t *fl, const bridge_description_t *d,
    const bridge_field_t *f)
{
    char name[SAVE_NAME_MOST + 1] = "";
    const bridge_description_t *sub = nullptr;
    bool good = false;

    if (fl->depth == SAVE_DEPTH_MOST)
        return (save_world_fail(fl->w, "a type nests more than 8 types deep"));
    if (!save_copy_text(d, f->type, f->type_len, name))
        return (save_world_fail(fl->w, SAVE_BAD));
    sub = save_describe(fl->w, name, 0);
    good = sub && add_items(fl, f, sub);
    free((void *)sub);
    return (good);
}

static bool add_field(save_flat_t *fl, const bridge_description_t *d,
    const bridge_field_t *f)
{
    uint32_t len = fl->len;
    bool good = push(fl, (const char *)d + f->name, f->name_len);

    if (good && f->kind == BRIDGE_FIELD_STRUCT)
        good = add_struct(fl, d, f);
    else if (good)
        good = save_put_items(fl, d, f);
    fl->len = len;
    fl->path[len] = '\0';
    return (good);
}

bool save_flatten(save_flat_t *fl, const bridge_description_t *d)
{
    const bridge_field_t *f = (const void *)((const uint8_t *)d + d->fields);
    bool good = true;

    for (uint32_t i = 0; good && i < d->field_count; i++)
        good = add_field(fl, d, &f[i]);
    return (good);
}
