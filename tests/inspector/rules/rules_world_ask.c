/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#include "rules_world.h"

static uint64_t next(uint64_t *x)
{
    *x ^= *x << 13;
    *x ^= *x >> 7;
    *x ^= *x << 17;
    return (*x);
}

uint32_t world_pick(uint64_t *x, uint32_t below)
{
    return ((uint32_t)(next(x) % below));
}

const char *world_ask(world_rules_t *w, const refusal_t *r)
{
    char why[RPC_TEXT_MOST] = "";
    inspector_source_t source = {};
    inspector_config_t c = {};
    inspector_t *in = nullptr;
    const char *out = nullptr;
    size_t n = 0;

    w->kept = r->fault;
    source = rpc_get_source(&w->kept, "full");
    c = (inspector_config_t){ &source, 256, r->page, LIST_PAGE,
        RPC_TEXT_MOST, RPC_TEXT_MOST, r->room,
        r->fault == FAKE_READ_ONLY ? nullptr : "game:tools@1.0.0" };
    fake_add_world(&source);
    in = inspector_open(&c, why);
    n = inspector_answer(in, r->request, strlen(r->request), &out);
    (void)snprintf(w->answer, sizeof(w->answer), "%.*s", (int)n,
        out ? out : "");
    inspector_close(in);
    return (w->answer);
}

bool world_has_items(const page_ask_t *p, const char *a, uint32_t take)
{
    static const uint32_t IDS[ENTITY_COUNT] = { 5, 7, 8, 9 };
    const char *const key = p->types ? "{\"index\":" : "{\"id\":";
    const char *at = a;
    char want[ASK_MOST] = "";
    uint32_t i = p->from;

    for (; at && i < p->from + take; i++) {
        (void)snprintf(want, sizeof(want), "%s%" PRIu32 ",", key,
            p->types ? i : IDS[i]);
        at = strstr(at, key);
        at = at && !strncmp(at, want, strlen(want)) ? at + 1 : nullptr;
    }
    return (at && !strstr(at, key));
}
