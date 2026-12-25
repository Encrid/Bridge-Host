/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "save.h"

static const bridge_description_t *find_named(save_texts_t *x,
    const bridge_description_t *d, const bridge_field_t *f)
{
    const bridge_description_t *sub = nullptr;

    save_spend_names(x, f);
    for (uint32_t i = 0; i < x->t->described_count; i++) {
        sub = x->t->described[i].at;
        if (save_is_named(sub, (const char *)d + f->type, f->type_len))
            return (sub);
    }
    return (nullptr);
}

static bool add_item(save_texts_t *x, const bridge_description_t *sub,
    uint64_t at)
{
    uint32_t found = x->found;

    if (!sub) {
        save_add_head(x, at, 1, SAVE_NONE);
        return (true);
    }
    x->depth++;
    save_walk_texts(x, sub, at);
    x->depth--;
    return (save_goes_on(x, found));
}

static void add_field(save_texts_t *x, const bridge_description_t *d,
    const bridge_field_t *f, uint64_t base)
{
    const bridge_description_t *sub = nullptr;
    uint64_t items = f->count ? f->count : 1;
    uint64_t width = x->refs ? SAVE_REF_WIDTH : SAVE_TEXT_WIDTH;
    bool on = true;

    if (f->kind == BRIDGE_FIELD_STRUCT) {
        sub = find_named(x, d, f);
        width = sub ? sub->declaration.size : 0;
        x->bad |= !sub;
        x->deep = x->depth == SAVE_DEPTH_MOST;
    }
    if (!save_fits(x, d, f, items * width))
        x->bad = true;
    for (uint64_t k = 0; k < items && on && !x->bad && !x->deep; k++)
        on = add_item(x, sub, base + f->offset + k * width);
}

void save_walk_texts(save_texts_t *x, const bridge_description_t *d,
    uint64_t base)
{
    const bridge_field_t *f = (const void *)((const uint8_t *)d + d->fields);
    bool ref = false;

    save_spend(x, d->field_count);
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

uint32_t save_list_fields(const save_type_t *t, uint32_t *out,
    save_seen_t *seen, enum save_list list)
{
    const bridge_description_t *d = t->described[0].at;
    save_texts_t x = { t, out, 0, d->declaration.size, 0, 0, seen->steps,
        false, false, list == SAVE_REFS, {} };

    save_walk_texts(&x, d, 0);
    *seen = (save_seen_t){ x.steps, x.deep, {} };
    return (x.bad || x.deep ? SAVE_NONE : x.found);
}
