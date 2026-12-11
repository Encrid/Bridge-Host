/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "reads.h"

static const uint8_t WIDTHS[] = { 0, 1, 1, 1, 1, 2, 2, 4, 4, 8, 8, 4, 8, 4, 4,
    8, 0 };

static void print_special(const mirror_t *m, const save_field_t *f,
    const uint8_t *at)
{
    bridge_text_t text = {};
    float real = 0;

    memcpy(&real, at, f->kind == BRIDGE_FIELD_FLOAT ? sizeof(real) : 0);
    memcpy(&text, at, f->kind == BRIDGE_FIELD_TEXT ? sizeof(text) : 0);
    if (f->kind == BRIDGE_FIELD_TEXT)
        printf("'%.*s'", (int)text.len, m->arena + text.at);
    else
        printf("%g", real);
}

static void print_item(const mirror_t *m, const save_field_t *f,
    const uint8_t *at)
{
    uint32_t width = f->width ? f->width : WIDTHS[f->kind];
    uint32_t shift = 64 - 8 * width;
    uint64_t item = 0;

    if (f->kind == BRIDGE_FIELD_TEXT || f->kind == BRIDGE_FIELD_FLOAT) {
        print_special(m, f, at);
        return;
    }
    memcpy(&item, at, width);
    if (f->kind % 2 && f->kind < BRIDGE_FIELD_FLOAT)
        printf("%lld", (long long)(item << shift) >> shift);
    else
        printf("%llu", (unsigned long long)item);
}

bool mirror_attach(void *ud, uint64_t id, uint32_t type, const void *value)
{
    const mirror_t *m = ud;
    const save_type_t *t = m->source.get_type(m->source.ud, type);
    const save_field_t *f = t->fields;

    printf("attach %llu %s:", (unsigned long long)id, t->name);
    for (uint32_t i = 0; i < t->field_count; i++, f++) {
        printf(" %s=", f->path);
        for (uint32_t k = 0; k < f->count; k++) {
            printf(k ? "," : "");
            print_item(m, f, (const uint8_t *)value + f->offset
                + k * (f->width ? f->width : WIDTHS[f->kind]));
        }
    }
    printf("\n");
    return (true);
}

bool mirror_put_text(void *ud, void *cell, const char *text, uint32_t len)
{
    mirror_t *m = ud;
    bridge_text_t at = { m->used, len };

    memcpy(m->arena + m->used, text, len);
    m->used += len;
    memcpy(cell, &at, sizeof(at));
    return (true);
}

bool mirror_set_on(void *, uint64_t id, uint32_t type, bool on)
{
    printf("on %llu %u: %s\n", (unsigned long long)id, type,
        on ? "true" : "false");
    return (true);
}
