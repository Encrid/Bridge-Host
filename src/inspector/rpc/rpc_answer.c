/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "rpc.h"

#if defined(BH_TEST_CUT_BATCH) && !defined(BH_TEST_BUILD)
    #error BH_TEST_CUT_BATCH is for the test build of Bridge-Host only
#endif
#ifdef BH_TEST_CUT_BATCH
constexpr bool CUT_BATCH = true;
#else
constexpr bool CUT_BATCH = false;
#endif
#if defined(BH_TEST_CUT_METHOD_KIND) && !defined(BH_TEST_BUILD)
    #error BH_TEST_CUT_METHOD_KIND is for the test build of Bridge-Host only
#endif
#ifdef BH_TEST_CUT_METHOD_KIND
constexpr bool CUT_METHOD_KIND = true;
#else
constexpr bool CUT_METHOD_KIND = false;
#endif

static void put_head(rpc_call_t *call, const char *member)
{
    const json_token_t *t = call->id >= 0 ? &call->r->tokens[call->id]
        : nullptr;
    bool quoted = t && t->kind == JSON_STRING;

    json_put_text(call->w, "{\"jsonrpc\":\"2.0\",\"id\":");
    if (!t)
        json_put_text(call->w, "null");
    else
        json_put(call->w, call->r->text + t->start - quoted,
            t->len + 2 * quoted);
    json_put_text(call->w, ",\"");
    json_put_text(call->w, member);
    json_put_text(call->w, "\":");
}

static size_t put_error(rpc_call_t *call, int32_t code, const char *message)
{
    call->w->len = 0;
    call->w->full = false;
    put_head(call, "error");
    json_put_text(call->w, "{\"code\":");
    json_put_int(call->w, code);
    json_put_text(call->w, ",\"message\":");
    json_put_string(call->w, message);
    json_put_text(call->w, "}}");
    return (call->w->full ? 0 : call->w->len);
}

static const char *check_request(rpc_call_t *call)
{
    const json_reader_t *r = call->r;
    int32_t id = json_find(r, 0, "id");
    int32_t method = json_find(r, 0, "method");

    if (!CUT_BATCH && r->tokens[0].kind == JSON_ARRAY)
        return ("a batch is not served: send one request at a time");
    if (r->tokens[0].kind != JSON_OBJECT)
        return ("a request is a JSON object");
    if (id >= 0 && r->tokens[id].kind != JSON_STRING
        && r->tokens[id].kind != JSON_NUMBER
        && r->tokens[id].kind != JSON_NULL)
        return ("id is a string, a number or null");
    call->id = id;
    call->params = json_find(r, 0, "params");
    if (!json_is(r, json_find(r, 0, "jsonrpc"), "2.0"))
        return ("jsonrpc is \"2.0\"");
    if (method < 0 || (!CUT_METHOD_KIND
        && r->tokens[method].kind != JSON_STRING))
        return ("method is a string");
    return (nullptr);
}

static size_t run_request(rpc_call_t *call)
{
    const char *bad = check_request(call);
    rpc_run_t run = bad ? nullptr : rpc_find_method(call);
    int32_t code = 0;

    if (bad)
        return (put_error(call, INSPECTOR_INVALID_REQUEST, bad));
    if (call->params >= 0 && call->r->tokens[call->params].kind != JSON_OBJECT)
        return (put_error(call, INSPECTOR_INVALID_PARAMS,
            "params is an object"));
    if (!run)
        return (put_error(call, INSPECTOR_NO_METHOD, "method not found"));
    put_head(call, "result");
    code = run(call);
    json_put_text(call->w, "}");
    if (!code && call->w->full)
        code = rpc_refuse_past(call, "the bytes of the answer", call->in->room,
            "room");
    if (code)
        return (put_error(call, code, call->error));
    return (call->w->len);
}

size_t inspector_answer(inspector_t *in, const char *request, size_t len,
    const char **answer)
{
    json_reader_t r = { request, in->tokens, (uint32_t)len, 0, 0,
        in->tokens_most, 0, false, {} };
    json_writer_t w = { (char *)in->described + in->describe, in->room, 0,
        false, {} };
    rpc_call_t call = { in, &r, &w, -1, -1, nullptr };
    int32_t code = rpc_read_request(&call, &r, len);
    size_t n = 0;

    *answer = w.out;
    if (code)
        return (put_error(&call, code, call.error));
    n = run_request(&call);
    if (r.tokens[0].kind == JSON_OBJECT && json_find(&r, 0, "id") < 0)
        return (0);
    return (n);
}
