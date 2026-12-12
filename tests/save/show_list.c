/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "fake.h"

static const char *const GIVEN[] = { "bool", "char", "int8_t", "uint8_t",
    "int16_t", "uint16_t", "int32_t", "uint32_t", "int64_t", "uint64_t",
    "float", "double" };
static const uint8_t WIDTHS[] = { 1, 1, 1, 1, 2, 2, 4, 4, 8, 8, 4, 8 };
constexpr uint32_t GIVEN_COUNT = sizeof(GIVEN) / sizeof(GIVEN[0]);

static uint32_t find_given(const bridge_description_t *d,
    const bridge_field_t *f)
{
    uint32_t k = 0;

    while (k < GIVEN_COUNT && (strlen(GIVEN[k]) != f->type_len
        || memcmp(GIVEN[k], (const char *)d + f->type, f->type_len)))
        k++;
    return (k);
}

static void show_structs(show_t *s, const bridge_description_t *sub,
    const uint8_t *items, uint32_t count)
{
    uint32_t len = s->len;

    for (uint32_t k = 0; k < count; k++) {
        s->len += (uint32_t)snprintf(s->path + s->len, SHOW_PATH - s->len,
            "[%u]", k);
        show_fields(s, sub, items + (size_t)k * sub->declaration.size);
        s->len = len;
    }
}

void show_list(show_t *s, const bridge_description_t *d,
    const bridge_field_t *f, const uint8_t *at)
{
    const bridge_description_t *sub = show_find(s->t, d, f);
    uint32_t k = find_given(d, f);
    const void *items = nullptr;
    uint32_t count = s->get_list(s->ud, s->value,
        (uint32_t)(at - s->value), &items);
    uint32_t len = s->len;

    s->len += (uint32_t)snprintf(s->path + s->len, SHOW_PATH - s->len,
        "%.*s", (int)f->name_len, (const char *)d + f->name);
    if (sub)
        show_structs(s, sub, items, count);
    else
        printf(" %s=[", s->path);
    for (uint32_t i = 0; !sub && i < count && k < GIVEN_COUNT; i++) {
        printf(i ? "," : "");
        show_item(s, (enum bridge_field_kind)(k + 1), WIDTHS[k],
            (const uint8_t *)items + (size_t)i * WIDTHS[k]);
    }
    printf("%s", sub ? "" : "]");
    s->len = len;
}
