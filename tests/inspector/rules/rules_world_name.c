/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#include "rules_world.h"

static const char *const NAMES[] = { "game:Body", "game:Dead",
    "game:Flags", "game:Lit", "game:Loop", "game:Mode", "game:Score",
    "game:Vec", "game:World", "game:Zone", "game:Hit", "game:Ring" };
static const char NAME_TEXT[] = "{\"code\":-32602,\"message\":\"name is a "
    "string of 1 to 127 bytes, with no escape\"}";
static const char NONE_TEXT[] = "{\"code\":-32602,\"message\":\"the world "
    "holds no type of this name\"}";

static const uint32_t FORCED_LENS[] = { 0, 128, 127 };

const char *const WORLD_NAME_REACH[] = { "held", "not-held", "not-string",
    "escape", "empty", "bytes-127", "bytes-128" };
const uint32_t WORLD_NAME_REACH_COUNT = 7;

static void make_name(name_ask_t *n, uint64_t *x)
{
    n->shape = world_pick(x, 5);
    n->number = world_pick(x, NAME_ROOM);
    n->len = n->shape == 1 ? 120 + world_pick(x, 16) : n->number;
    if (n->shape == 0) {
        (void)snprintf(n->name, sizeof(n->name), "%s",
            NAMES[world_pick(x, FAKE_TYPES)]);
        n->held = true;
    }
    for (uint32_t i = 0; (n->shape == 1 || n->shape == 2) && i < n->len;
        i++)
        n->name[i] = (char)('a' + world_pick(x, 26));
    if (n->shape == 1 || n->shape == 2)
        n->name[n->len] = '\0';
    if (n->shape == 3) {
        (void)snprintf(n->name, sizeof(n->name), "game:Bod\\u00%02x",
            0x61 + world_pick(x, 26));
        n->escape = true;
    }
    n->len = (uint32_t)strlen(n->name);
}

static void make_request(name_ask_t *n)
{
    if (n->shape == 4)
        (void)snprintf(n->request, sizeof(n->request), "{\"jsonrpc\":\"2.0\","
            "\"id\":7,\"method\":\"world.type\",\"params\":{\"name\":%" PRIu32
            "}}", n->number);
    else
        (void)snprintf(n->request, sizeof(n->request), "{\"jsonrpc\":\"2.0\","
            "\"id\":7,\"method\":\"world.type\",\"params\":{\"name\":\"%s\"}}",
            n->name);
}

static void make_want(const name_ask_t *n, bool loose, char *want,
    size_t room)
{
    if (n->shape == 4 || n->escape || n->len == 0
        || n->len > INSPECTOR_NAME_MOST + loose)
        (void)snprintf(want, room, "{\"jsonrpc\":\"2.0\",\"id\":7,"
            "\"error\":%s}", NAME_TEXT);
    else if (!n->held)
        (void)snprintf(want, room, "{\"jsonrpc\":\"2.0\",\"id\":7,"
            "\"error\":%s}", NONE_TEXT);
    else
        (void)snprintf(want, room, "{\"jsonrpc\":\"2.0\",\"id\":7,"
            "\"result\":{\"name\":\"%s\",", n->name);
}

static void force_reach(world_rules_t *w, name_ask_t *n)
{
    if (w->force >= 0 && w->force < FORCED) {
        n->shape = 2;
        n->len = FORCED_LENS[w->force];
        n->held = false;
        n->escape = false;
        memset(n->name, 'a', n->len);
        n->name[n->len] = '\0';
    }
    world_reach(w, n->held ? "held" : "not-held");
    if (n->shape == 4)
        world_reach(w, "not-string");
    if (n->escape)
        world_reach(w, "escape");
    if (n->shape != 4 && n->len == 0)
        world_reach(w, "empty");
    if (n->len == INSPECTOR_NAME_MOST)
        world_reach(w, "bytes-127");
    if (n->len == INSPECTOR_NAME_MOST + 1)
        world_reach(w, "bytes-128");
}

const char *world_name_fault(world_rules_t *w, uint64_t *x, bool loose)
{
    name_ask_t n = {};
    char want[ASK_MOST] = "";
    const char *a = nullptr;

    make_name(&n, x);
    force_reach(w, &n);
    make_request(&n);
    a = world_ask(w, &(refusal_t){ 0, LIST_ROWS, 0, n.request, "" });
    make_want(&n, loose, want, sizeof(want));
    if (!strncmp(a, want, strlen(want)))
        return (nullptr);
    (void)snprintf(w->fault, sizeof(w->fault), "%s gives %s", n.request, a);
    return (w->fault);
}
