/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "save.h"

static const char *const GIVEN[] = { "bool", "char", "int8_t", "uint8_t",
    "int16_t", "uint16_t", "int32_t", "uint32_t", "int64_t", "uint64_t",
    "float", "double" };
static const uint8_t GIVEN_SIZES[] = { 1, 1, 1, 1, 2, 2, 4, 4, 8, 8, 4, 8 };
constexpr uint32_t GIVEN_COUNT = sizeof(GIVEN) / sizeof(GIVEN[0]);

uint32_t save_given_size(const char *name, uint32_t len)
{
    uint32_t k = 0;

    while (k < GIVEN_COUNT && (strlen(GIVEN[k]) != len
        || memcmp(GIVEN[k], name, len)))
        k++;
    return (k < GIVEN_COUNT ? GIVEN_SIZES[k] : 0);
}

static uint32_t find_item(const save_type_t *t, const char *name,
    uint32_t len)
{
    uint32_t i = 0;

    while (i < t->described_count
        && !save_is_named(t->described[i].at, name, len))
        i++;
    return (i < t->described_count ? i : SAVE_NONE);
}

void save_add_head(save_texts_t *x, uint64_t at, uint32_t size, uint32_t item)
{
    const uint32_t head[SAVE_HEAD_WORDS] = { (uint32_t)at, size, item };
    size_t words = x->refs ? 1 : SAVE_HEAD_WORDS;

    x->bad |= save_is_full(x);
    if (x->bad)
        return;
    if (x->out)
        memcpy(x->out + words * x->found, head, words * sizeof(*head));
    x->found++;
}

void save_add_list(save_texts_t *x, const bridge_description_t *d,
    const bridge_field_t *f, uint64_t base)
{
    const char *name = (const char *)d + f->type;
    uint32_t size = save_given_size(name, f->type_len);
    uint32_t item = size ? SAVE_NONE : find_item(x->t, name, f->type_len);
    const bridge_description_t *sub = item == SAVE_NONE ? nullptr
        : x->t->described[item].at;

    size = sub ? sub->declaration.size : size;
    save_spend_names(x, f);
    x->bad |= !size || !f->count
        || !save_fits(x, d, f, SAVE_TEXT_WIDTH + (uint64_t)f->count * size);
    if (!x->bad)
        save_add_head(x, base + f->offset, size, item);
}
