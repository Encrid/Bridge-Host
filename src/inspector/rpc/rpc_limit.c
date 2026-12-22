/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "rpc.h"

int32_t rpc_refuse_limit(rpc_call_t *call, const char *what,
    const uint64_t counts[2], const char *setting)
{
    inspector_t *in = call->in;

    snprintf(in->fault, sizeof(in->fault),
        "%s are %llu, past the %llu of [inspector] %s", what,
        (unsigned long long)counts[0], (unsigned long long)counts[1],
        setting);
    return (rpc_refuse(call, INSPECTOR_LIMIT, in->fault));
}

int32_t rpc_refuse_past(rpc_call_t *call, const char *what, uint64_t most,
    const char *setting)
{
    inspector_t *in = call->in;

    snprintf(in->fault, sizeof(in->fault),
        "%s pass the %llu of [inspector] %s", what, (unsigned long long)most,
        setting);
    return (rpc_refuse(call, INSPECTOR_LIMIT, in->fault));
}

int32_t rpc_refuse_rows(rpc_call_t *call, const char *what, uint64_t count)
{
    const uint64_t counts[2] = { count, call->in->rows_most };

    return (rpc_refuse_limit(call, what, counts, "rows"));
}

int32_t rpc_refuse_describe(rpc_call_t *call, uint64_t need)
{
    inspector_t *in = call->in;
    const uint64_t counts[2] = { need + in->describe_most - in->describe,
        in->describe_most };

    return (rpc_refuse_limit(call, "the bytes of the descriptions and the "
        "values", counts, "describe"));
}

int32_t rpc_read_request(rpc_call_t *call, json_reader_t *r, size_t len)
{
    inspector_t *in = call->in;
    const uint64_t counts[2] = { len, in->bytes };

    if (len > in->bytes)
        return (rpc_refuse_limit(call, "the bytes of the request", counts,
            "bytes"));
    if (!json_read(r))
        return (0);
    if (r->full)
        return (rpc_refuse_past(call, "the tokens of the request",
            in->tokens_most, "tokens"));
    return (rpc_refuse(call, INSPECTOR_PARSE_ERROR,
        "the request is not JSON, or it nests more than 32 levels"));
}
