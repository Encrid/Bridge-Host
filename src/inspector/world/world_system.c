/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "world.h"

static const char *const ACCESS[] = { "", "read", "write" };
static const char *const OPERS[] = { "", "and", "not", "optional", "changed",
    "or", "target_and", "target_not" };

static int32_t put_term(world_t *wd, const bridge_system_term_t *term)
{
    json_writer_t *w = wd->call->w;
    world_type_t t = {};
    int32_t code = 0;

    if (term->access - 1U > 1 || term->oper - 1U > 6)
        return (rpc_refuse(wd->call, INSPECTOR_SOURCE_REFUSED,
            "the source gave a term of no known access or operator"));
    code = world_describe(wd, nullptr, term->type, &t);
    wd->used = 0;
    if (code)
        return (code > 0 ? world_bad(wd) : code);
    json_put_text(w, "{\"type\":");
    json_put_bytes(w, world_text(&t, t.d->declaration.name,
        t.d->declaration.name_len), t.d->declaration.name_len);
    json_put_text(w, ",\"access\":");
    json_put_string(w, ACCESS[term->access]);
    json_put_text(w, ",\"oper\":");
    json_put_string(w, OPERS[term->oper]);
    json_put_text(w, "}");
    return (0);
}

static int32_t put_terms(world_t *wd, uint32_t system)
{
    inspector_t *in = wd->call->in;
    bridge_system_term_t *terms = in->rows;
    int count = in->source.system_terms(in->source.ud, system, terms,
        (int)in->rows_most);
    int32_t code = 0;

    if (count < 0)
        return (rpc_refuse(wd->call, INSPECTOR_SOURCE_REFUSED,
            "the source refused the terms of the system"));
    if ((uint32_t)count > in->rows_most)
        return (rpc_refuse(wd->call, INSPECTOR_INTERNAL,
            "the terms pass the room of the rows"));
    json_put_text(wd->call->w, ",\"terms\":[");
    for (int i = 0; !code && i < count; i++) {
        json_put_text(wd->call->w, i ? "," : "");
        code = put_term(wd, &terms[i]);
    }
    json_put_text(wd->call->w, "]");
    return (code);
}

static int32_t put_after(rpc_call_t *call, uint32_t system)
{
    inspector_t *in = call->in;
    uint32_t *after = in->rows;
    const char *comma = "";
    int count = in->source.system_after(in->source.ud, system, after,
        (int)in->rows_most);

    if (count < 0)
        return (rpc_refuse(call, INSPECTOR_SOURCE_REFUSED,
            "the source refused the systems before the system"));
    if ((uint32_t)count > in->rows_most)
        return (rpc_refuse(call, INSPECTOR_INTERNAL,
            "the systems before the system pass the room of the rows"));
    json_put_text(call->w, ",\"after\":[");
    for (int i = 0; i < count; i++) {
        json_put_text(call->w, comma);
        json_put_uint(call->w, after[i]);
        comma = ",";
    }
    json_put_text(call->w, "]}");
    return (0);
}

static int32_t find_system(rpc_call_t *call, uint32_t *index,
    bridge_system_row_t *row)
{
    int32_t token = json_find(call->r, call->params, "index");
    int count = 0;
    int32_t code = 0;

    if (token < 0 || json_get_uint(call->r, token, index))
        return (rpc_refuse(call, INSPECTOR_INVALID_PARAMS,
            "index is a whole number of 32 bits"));
    code = world_get_systems(call, &count);
    if (!code && *index >= (uint32_t)count)
        code = rpc_refuse(call, INSPECTOR_INVALID_PARAMS,
            "the world holds no system at this index");
    if (!code)
        *row = ((const bridge_system_row_t *)call->in->rows)[*index];
    return (code);
}

int32_t world_run_system(rpc_call_t *call)
{
    world_t wd = { call, {}, nullptr, nullptr, 0, 0, 0, 0 };
    bridge_system_row_t row = {};
    uint32_t index = 0;
    int32_t code = find_system(call, &index, &row);

    if (code)
        return (code);
    world_put_system(call->w, &row, index);
    code = put_terms(&wd, index);
    return (code ? code : put_after(call, index));
}
