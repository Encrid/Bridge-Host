/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world.h"

int32_t world_check_writer(rpc_call_t *call)
{
    if (!call->in->identity)
        return (rpc_refuse(call, INSPECTOR_NO_METHOD,
            "the inspector is read only: the host names no module"));
    return (0);
}

int32_t world_build(world_t *wd, const world_type_t *t, int32_t value,
    uint8_t **out)
{
    uint32_t size = t->d->declaration.size;
    int32_t code = world_take_top(wd, size, out);
    uint8_t *bytes = *out;

    if (code)
        return (code);
    if (wd->base)
        memcpy(bytes, wd->base, size);
    else
        memset(bytes, 0, size);
    return (world_take_value(wd, t, value, bytes));
}

int32_t world_write(world_t *wd, const bridge_edit_t *e, const char *refused,
    const char *done)
{
    inspector_t *in = wd->call->in;

    if (in->source.write(in->source.ud, in->identity, e, 1))
        return (rpc_refuse(wd->call, INSPECTOR_SOURCE_REFUSED, refused));
    json_put_text(wd->call->w, "{\"");
    json_put_text(wd->call->w, done);
    json_put_text(wd->call->w, "\":true}");
    return (0);
}
