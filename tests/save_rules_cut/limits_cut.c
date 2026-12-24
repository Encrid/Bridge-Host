/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "limits.h"
#include "save.h"

bool save_add_rows(uint32_t *total, uint32_t rows)
{
    *total += rows;
    return (true);
}

bool save_add_items(size_t *need, uint32_t count, uint32_t size)
{
    *need = ((*need + 7) & ~(size_t)7) + (size_t)count * size;
    return (true);
}

bool save_fits(const save_texts_t *x, const bridge_description_t *,
    const bridge_field_t *f, uint64_t bytes)
{
    return (f->offset + bytes <= x->size);
}

bool save_is_full(const save_texts_t *)
{
    return (false);
}

bool save_goes_on(save_texts_t *x, uint32_t)
{
    x->empty++;
    x->bad |= x->empty > SAVE_EMPTY_MOST && !limit_get()->many;
    return (true);
}
