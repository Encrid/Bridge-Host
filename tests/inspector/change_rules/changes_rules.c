/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#include <string.h>

#include "changes.h"

static void draw_value(void)
{
    change_t *c = change_get();
    const char *comma = "";

    c->len = 0;
    change_say("{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":\"world.set\","
        "\"params\":{\"id\":5,\"name\":\"t:Root\",\"value\":{");
    for (uint32_t i = 0; i < c->types[CHANGE_ROOT].field_count; i++) {
        if (!change_pick(4)) {
            c->reach[3]++;
            continue;
        }
        change_say("%s\"%s\":", comma, c->fields[i].name);
        change_draw_field(&c->fields[i]);
        comma = ",";
    }
    change_say("}}}");
}

const char *change_check_set(void)
{
    change_t *c = change_get();

    change_draw_types();
    for (uint32_t i = 0; i < CHANGE_BYTES; i++)
        c->old[i] = (uint8_t)change_pick(256);
    memcpy(c->now, c->old, CHANGE_BYTES);
    draw_value();
    if (!change_send())
        return ("a right change is refused");
    if (memcmp(c->got, c->now, c->types[CHANGE_ROOT].size))
        return ("a change writes other bytes than its value states");
    return (nullptr);
}

const char *change_check_sizes(void)
{
    change_t *c = change_get();
    fake_type_t *t = &c->types[CHANGE_WHOLE];
    bool good = false;

    change_draw_types();
    t->size = change_pick(20);
    good = t->size - 1 < 8;
    c->reach[good]++;
    c->len = 0;
    change_say("{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":\"world.attach\","
        "\"params\":{\"id\":5,\"name\":\"t:Whole\",\"value\":%s}}",
        t->kind == BRIDGE_ENUM ? "\"four\"" : "[\"four\"]");
    if (change_send() != (good != c->mutant))
        return (good ? "a whole number of a right size is refused"
            : "a whole number of a wrong size is taken");
    if (good && (c->got[0] != 4 || (t->size > 1 && c->got[t->size - 1])))
        return ("a whole number has other bytes than its constant");
    return (good || strstr(c->answer, "-32000") ? nullptr
        : "a wrong size gives another error");
}
