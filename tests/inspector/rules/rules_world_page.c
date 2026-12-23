/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#include "rules_world.h"

static const char MOST_TEXT[] = "{\"code\":-32602,\"message\":\"most is a "
    "whole number, from 1 to the page of the inspector\"}";

static void make(page_ask_t *p, uint64_t *x)
{
    const char *method = "entities";
    const char *key = ",\"x\":";

    p->types = world_pick(x, 2);
    p->count = p->types ? FAKE_TYPES : ENTITY_COUNT;
    p->from = world_pick(x, p->count);
    p->most = world_pick(x, LIST_PAGE + 3);
    p->given = world_pick(x, 4);
    p->id = world_pick(x, 1'000'000);
    if (p->types)
        method = "types";
    if (p->given)
        key = ",\"most\":";
    (void)snprintf(p->request, sizeof(p->request), "{\"jsonrpc\":\"2.0\","
        "\"id\":%" PRIu32 ",\"method\":\"world.%s\",\"params\":{\"from\":%"
        PRIu32 "%s%" PRIu32 "}}", p->id, method, p->from, key, p->most);
}

static bool refused_well(const page_ask_t *p, const char *a)
{
    char want[ASK_MOST] = "";

    (void)snprintf(want, sizeof(want), "{\"jsonrpc\":\"2.0\",\"id\":%"
        PRIu32 ",\"error\":%s}", p->id, MOST_TEXT);
    return (!strcmp(a, want));
}

static bool listed_well(const page_ask_t *p, const char *a)
{
    char want[ASK_MOST] = "";
    uint32_t take = p->given ? p->most : LIST_PAGE;
    uint32_t got = 0;

    take = take < p->count - p->from ? take : p->count - p->from;
    got = (uint32_t)world_count_of(a, p->types ? "{\"index\":" : "{\"id\":");
    (void)snprintf(want, sizeof(want), "],\"count\":%" PRIu32 ",\"next\":",
        p->count);
    if (got != take || !strstr(a, want))
        return (false);
    if (p->from + take < p->count)
        (void)snprintf(want, sizeof(want), "\"next\":%" PRIu32 "}}",
            p->from + take);
    else
        (void)snprintf(want, sizeof(want), "\"next\":null}}");
    return (strstr(a, want) != nullptr);
}

const char *world_page_fault(world_rules_t *w, uint64_t *x, bool wide)
{
    page_ask_t p = {};
    const char *a = nullptr;
    bool good = false;

    make(&p, x);
    a = world_ask(w, &(refusal_t){ 0, LIST_ROWS, 0, p.request, "" });
    if (p.given && (p.most == 0 || p.most > LIST_PAGE + wide))
        good = refused_well(&p, a);
    else
        good = listed_well(&p, a);
    if (good)
        return (nullptr);
    (void)snprintf(w->fault, sizeof(w->fault), "%s gives %s", p.request, a);
    return (w->fault);
}
