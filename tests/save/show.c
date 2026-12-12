/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "fake.h"

static const uint8_t WIDTHS[] = { 0, 1, 1, 1, 1, 2, 2, 4, 4, 8, 8, 4, 8, 0,
    0, 8, 0, 8, 8, 8 };

static void put_path(show_t *s, const bridge_description_t *d,
    const bridge_field_t *f, int k)
{
    s->len += (uint32_t)snprintf(s->path + s->len, SHOW_PATH - s->len, "%.*s",
        (int)f->name_len, (const char *)d + f->name);
    if (k >= 0)
        s->len += (uint32_t)snprintf(s->path + s->len, SHOW_PATH - s->len,
            "[%d]", k);
}

void show_item(const show_t *s, enum bridge_field_kind kind, uint32_t width,
    const uint8_t *at)
{
    uint32_t shift = 64 - 8 * width;
    const void *text = nullptr;
    uint64_t item = 0;
    float real = 0;
    double wide = 0;

    memcpy(&item, at, width);
    memcpy(&real, &item, sizeof(real));
    memcpy(&wide, &item, sizeof(wide));
    if (kind == BRIDGE_FIELD_TEXT) {
        item = s->get_list(s->ud, s->value, (uint32_t)(at - s->value), &text);
        printf("'%.*s'", (int)item, (const char *)text);
        return;
    }
    if (kind == BRIDGE_FIELD_FLOAT || kind == BRIDGE_FIELD_DOUBLE)
        printf("%g", kind == BRIDGE_FIELD_FLOAT ? real : wide);
    else if (kind % 2 && kind > BRIDGE_FIELD_BOOL && kind < BRIDGE_FIELD_FLOAT)
        printf("%lld", (long long)(item << shift) >> shift);
    else
        printf("%llu", (unsigned long long)item);
}

static void show_field(show_t *s, const bridge_description_t *d,
    const bridge_field_t *f, const uint8_t *at)
{
    const bridge_description_t *sub = show_find(s->t, d, f);
    uint32_t width = sub ? sub->declaration.size : WIDTHS[f->kind];
    uint32_t len = s->len;
    bool each = f->count && (f->kind == BRIDGE_FIELD_TEXT
        || f->kind == BRIDGE_FIELD_STRUCT);

    at += f->offset;
    for (uint32_t k = 0; k < (f->count ? f->count : 1); k++, at += width) {
        put_path(s, d, f, each ? (int)k : -1);
        if (f->kind == BRIDGE_FIELD_STRUCT)
            show_fields(s, sub, at);
        else if (each || !k)
            printf(" %s=", s->path);
        else
            printf(",");
        if (f->kind != BRIDGE_FIELD_STRUCT)
            show_item(s, f->kind, width, at);
        s->len = len;
    }
}

void show_fields(show_t *s, const bridge_description_t *d,
    const uint8_t *at)
{
    const bridge_field_t *f = (const void *)((const uint8_t *)d + d->fields);
    uint32_t len = s->len;

    if (len)
        s->path[s->len++] = '.';
    for (uint32_t i = 0; i < d->field_count; i++) {
        if (f[i].kind == BRIDGE_FIELD_LIST)
            show_list(s, d, &f[i], at + f[i].offset);
        else
            show_field(s, d, &f[i], at);
    }
    s->len = len;
}

void show_value(const save_type_t *t, const void *value,
    show_list_fn_t get_list, void *ud)
{
    static show_t s;

    s = (show_t){ t, get_list, ud, value, 0, 0, "" };
    show_fields(&s, t->described[0].at, value);
}
