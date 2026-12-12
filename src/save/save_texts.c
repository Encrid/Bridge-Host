/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "save.h"

static const bridge_description_t *find_named(const save_texts_t *x,
    const bridge_description_t *d, const bridge_field_t *f)
{
    const bridge_description_t *sub = nullptr;

    for (uint32_t i = 0; i < x->t->described_count; i++) {
        sub = x->t->described[i].at;
        if (save_is_named(sub, (const char *)d + f->type, f->type_len))
            return (sub);
    }
    return (nullptr);
}

static void add_items(save_texts_t *x, const bridge_description_t *sub,
    uint64_t at)
{
    if (!sub && !x->refs) {
        save_add_head(x, at, 1, SAVE_NONE);
        return;
    }
    if (!sub) {
        if (x->out)
            x->out[x->found] = (uint32_t)at;
        x->found++;
        return;
    }
    x->depth++;
    save_walk_texts(x, sub, at);
    x->depth--;
}

static void add_field(save_texts_t *x, const bridge_description_t *d,
    const bridge_field_t *f, uint64_t base)
{
    const bridge_description_t *sub = nullptr;
    uint64_t items = f->count ? f->count : 1;
    uint64_t width = x->refs ? SAVE_REF_WIDTH : SAVE_TEXT_WIDTH;

    if (f->kind == BRIDGE_FIELD_STRUCT) {
        sub = find_named(x, d, f);
        width = sub ? sub->declaration.size : 0;
        x->bad = !sub;
        x->deep = x->depth == SAVE_DEPTH_MOST;
    }
    if (base + f->offset + items * width > x->size)
        x->bad = true;
    for (uint64_t k = 0; k < items && !x->bad && !x->deep; k++)
        add_items(x, sub, base + f->offset + k * width);
}

void save_walk_texts(save_texts_t *x, const bridge_description_t *d,
    uint64_t base)
{
    const bridge_field_t *f = (const void *)((const uint8_t *)d + d->fields);
    bool ref = false;

    for (uint32_t i = 0; i < d->field_count && !x->bad && !x->deep; i++) {
        ref = f[i].kind >= BRIDGE_FIELD_REF_KEEP
            && f[i].kind <= BRIDGE_FIELD_REF_CASCADE;
        if (!x->refs && f[i].kind == BRIDGE_FIELD_LIST)
            save_add_list(x, d, &f[i], base);
        else if ((x->refs ? ref : f[i].kind == BRIDGE_FIELD_TEXT)
            || f[i].kind == BRIDGE_FIELD_STRUCT)
            add_field(x, d, &f[i], base);
    }
}

uint32_t save_list_fields(const save_type_t *t, uint32_t *out, bool *deep,
    enum save_list list)
{
    const bridge_description_t *d = t->described[0].at;
    save_texts_t x = { t, out, 0, d->declaration.size, 0, false, false,
        list == SAVE_REFS, 0 };

    save_walk_texts(&x, d, 0);
    *deep = x.deep;
    return (x.bad || x.deep ? SAVE_NONE : x.found);
}
