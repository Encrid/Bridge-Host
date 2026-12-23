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

static void make_name(name_ask_t *n, uint64_t *x)
{
    n->shape = world_pick(x, 5);
    n->len = world_pick(x, NAME_ROOM);
    if (n->shape == 0) {
        (void)snprintf(n->name, sizeof(n->name), "%s",
            NAMES[world_pick(x, FAKE_TYPES)]);
        n->held = true;
    }
    if (n->shape == 1)
        n->len = 120 + world_pick(x, 16);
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
            "}}", n->len);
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

const char *world_name_fault(world_rules_t *w, uint64_t *x, bool loose)
{
    name_ask_t n = {};
    char want[ASK_MOST] = "";
    const char *a = nullptr;

    make_name(&n, x);
    make_request(&n);
    a = world_ask(w, &(refusal_t){ 0, LIST_ROWS, 0, n.request, "" });
    make_want(&n, loose, want, sizeof(want));
    if (!strncmp(a, want, strlen(want)))
        return (nullptr);
    (void)snprintf(w->fault, sizeof(w->fault), "%s gives %s", n.request, a);
    return (w->fault);
}
