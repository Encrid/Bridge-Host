/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "save.h"

size_t save_size(const save_source_t *s)
{
    save_plan_t p;
    save_out_t count = { nullptr, 0 };
    size_t size = 0;

    if (save_plan_take(&p, s))
        size = save_put_all(&p, &count);
    save_plan_free(&p);
    return (size);
}

size_t save_write(const save_source_t *s, void *bytes, size_t len)
{
    save_plan_t p;
    save_out_t out = { nullptr, 0 };
    size_t size = 0;

    if (save_plan_take(&p, s))
        size = save_put_all(&p, &out);
    out.bytes = bytes;
    if (size && size <= len)
        size = save_put_all(&p, &out);
    else
        size = 0;
    save_plan_free(&p);
    return (size);
}
