/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#include "rules_world.h"

static const char *give_id(const refusal_t *r, uint32_t id, char *request,
    size_t room)
{
    const char *at = strstr(r->request, "\"id\":1,");

    if (!at)
        return ("a request of the list has no id 1");
    (void)snprintf(request, room, "%.*s\"id\":%" PRIu32 ",%s",
        (int)(at - r->request), r->request, id, at + 7);
    return (nullptr);
}

static const refusal_t *pick_entry(world_rules_t *w, uint64_t *x,
    bool swap, const refusal_t **t)
{
    uint32_t k = world_pick(x, w->refusal_count);

    if (w->force >= 0)
        k = (uint32_t)w->force % w->refusal_count;
    *t = &w->refusals[(k + swap) % w->refusal_count];
    return (&w->refusals[k]);
}

const char *world_refuse_fault(world_rules_t *w, uint64_t *x, bool swap)
{
    char request[ASK_MOST] = "";
    char want[ASK_MOST] = "";
    const refusal_t *t = nullptr;
    const refusal_t *r = pick_entry(w, x, swap, &t);
    uint32_t id = world_pick(x, 1'000'000);
    const char *bad = give_id(r, id, request, sizeof(request));
    refusal_t asked = { r->fault, r->page, r->room, request, "" };

    if (bad)
        return (bad);
    world_reach(w, r->error);
    (void)snprintf(want, sizeof(want), "{\"jsonrpc\":\"2.0\",\"id\":%" PRIu32
        ",\"error\":%s}", id, t->error);
    (void)snprintf(w->twice, sizeof(w->twice), "%s", world_ask(w, &asked));
    if (!strcmp(w->twice, want) && !strcmp(w->twice, world_ask(w, &asked)))
        return (nullptr);
    (void)snprintf(w->fault, sizeof(w->fault), "fault %d: %s gives %s",
        r->fault, request, w->twice);
    return (w->fault);
}
