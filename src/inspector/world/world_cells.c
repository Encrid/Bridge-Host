/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "world.h"

int32_t world_find_cell(world_t *wd, uint32_t type, uint64_t id,
    const bridge_cell_t **cell)
{
    inspector_t *in = wd->call->in;
    const bridge_cell_t *cells = in->rows;
    int count = in->source.read_cells(in->source.ud, type, in->rows,
        (int)in->rows_most);

    *cell = nullptr;
    if (count < 0)
        return (rpc_refuse(wd->call, INSPECTOR_SOURCE_REFUSED,
            "the source refused to list the cells of a type"));
    if ((uint32_t)count > in->rows_most)
        return (rpc_refuse_rows(wd->call, "the cells of a type",
            (uint64_t)count));
    for (int i = 0; i < count; i++)
        if (cells[i].id == id)
            *cell = &cells[i];
    return (0);
}

static int32_t put_cell(world_t *wd, uint32_t type, uint64_t id)
{
    world_type_t t = {};
    const bridge_cell_t *cell = nullptr;
    int32_t code = world_describe(wd, nullptr, type, &t);

    if (code)
        return (code > 0 ? world_bad(wd) : code);
    if (!world_in_cells(t.d->declaration.storage))
        return (0);
    code = world_find_cell(wd, type, id, &cell);
    if (code || !cell)
        return (code);
    json_put_text(wd->call->w, wd->shown++ ? ",{" : "{");
    world_put_head(wd->call->w, &t);
    json_put_text(wd->call->w, ",\"value\":");
    wd->of = (bridge_list_ref_t){ id, type, 0 };
    wd->base = cell->value;
    code = world_put_value(wd, &t, cell->value);
    json_put_text(wd->call->w, "}");
    return (code);
}

int32_t world_put_cells(world_t *wd, uint64_t id)
{
    inspector_t *in = wd->call->in;
    int types = in->source.count_types(in->source.ud);
    int32_t code = 0;

    if (types < 0)
        return (rpc_refuse(wd->call, INSPECTOR_SOURCE_REFUSED,
            "the source refused the count of the types"));
    for (int i = 0; !code && i < types; i++) {
        wd->used = 0;
        code = put_cell(wd, (uint32_t)i, id);
    }
    return (code);
}
