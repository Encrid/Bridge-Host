/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "save.h"

static void read_value(save_load_t *l, const save_field_in_t *f, bool write,
    const save_type_t *w)
{
    uint32_t width = f->width;
    uint32_t len = f->count * width;
    const save_field_t *wf = nullptr;
    const uint8_t *bytes;

    if (w && f->world != SAVE_NONE)
        wf = &w->fields[f->world];
    if (f->kind == BRIDGE_FIELD_TEXT)
        len = save_get_u32(&l->in);
    bytes = save_get(&l->in, len);
    if (!bytes || !wf || !write)
        return;
    if (f->kind == BRIDGE_FIELD_TEXT)
        l->in.bad = !l->t->put_text(l->t->ud, l->value + wf->offset,
            (const char *)bytes, len);
    else
        memcpy(l->value + wf->offset, bytes,
            (size_t)(f->count < wf->count ? f->count : wf->count) * width);
}

static bool attach_row(save_load_t *l, const save_type_in_t *t,
    const save_type_t *w, uint32_t place)
{
    uint64_t id = place == SAVE_SINGLETON ? 0 : l->map[place];

    if (!l->t->attach(l->t->ud, id, t->world, l->value))
        return (false);
    if (w->storage == BRIDGE_TOGGLE
        && !l->t->set_on(l->t->ud, id, t->world, l->on))
        return (false);
    l->r->values++;
    return (true);
}

static bool read_row(save_load_t *l, const save_type_in_t *t, bool write)
{
    uint32_t place = save_get_u32(&l->in);
    const uint8_t *on = t->storage == BRIDGE_TOGGLE ? save_get(&l->in, 1)
        : nullptr;
    const save_type_t *w = nullptr;

    if (place != SAVE_SINGLETON && place >= l->entity_count)
        l->in.bad = true;
    if (on && *on > 1)
        l->in.bad = true;
    l->on = !on || *on;
    if (t->world != SAVE_NONE)
        w = l->t->get_type(l->t->ud, t->world);
    if (w)
        memset(l->value, 0, w->size);
    for (uint32_t i = 0; i < t->field_count && !l->in.bad; i++)
        read_value(l, &l->fields[t->first + i], write, w);
    if (l->in.bad || !write || !w)
        return (!l->in.bad);
    return (attach_row(l, t, w, place));
}

static bool read_column(save_load_t *l, const save_type_in_t *t, bool write)
{
    uint32_t rows = save_get_u32(&l->in);
    bool good = !l->in.bad;

    for (uint32_t r = 0; r < rows && good; r++)
        good = read_row(l, t, write);
    return (good);
}

int save_walk(save_load_t *l, bool write)
{
    bool good = true;

    l->in.at = l->columns_at;
    l->in.len -= SAVE_HASH;
    for (uint32_t i = 0; i < l->type_count && good; i++)
        good = read_column(l, &l->types[i], write);
    l->in.len += SAVE_HASH;
    if (write && !good)
        return (save_fail(l, "the target refused a value"));
    if (!good || l->in.at != l->in.len - SAVE_HASH)
        return (save_fail(l, "the columns of the save do not fit its bytes"));
    return (0);
}
