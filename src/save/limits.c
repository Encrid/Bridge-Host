/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "save.h"

bool save_add_rows(uint32_t *total, uint32_t rows)
{
    if (rows > UINT32_MAX - *total)
        return (false);
    *total += rows;
    return (true);
}

bool save_add_items(size_t *need, uint32_t count, uint32_t size)
{
    *need = ((*need + 7) & ~(size_t)7) + (size_t)count * size;
    return (*need <= UINT32_MAX);
}

bool save_fits(const save_texts_t *x, const bridge_description_t *d,
    const bridge_field_t *f, uint64_t bytes)
{
    return (d->declaration.size <= x->size
        && f->offset + bytes <= d->declaration.size);
}

bool save_is_full(const save_texts_t *x)
{
    return (x->found >= x->size / SAVE_TEXT_WIDTH);
}

bool save_goes_on(save_texts_t *x, uint32_t found)
{
    if (x->found > found)
        return (true);
    x->empty++;
    x->bad |= x->empty > SAVE_EMPTY_MOST;
    return (false);
}
