/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#include <string.h>

#include "changes.h"

static uint64_t draw_constant(void)
{
    static const char *const NAMES[] = { "one", "two", "four" };
    const uint32_t v = change_pick(3);

    if (change_pick(2))
        change_say("\"%s\"", NAMES[v]);
    else
        change_say("%u", 1U << v);
    return (1ULL << v);
}

void change_draw_whole(uint8_t *to)
{
    const fake_type_t *t = &change_get()->types[CHANGE_WHOLE];
    const uint32_t count = change_pick(4);
    uint64_t all = 0;

    if (t->kind == BRIDGE_ENUM)
        all = draw_constant();
    else
        change_say("[");
    for (uint32_t i = 0; t->kind != BRIDGE_ENUM && i < count; i++) {
        change_say("%s", i ? "," : "");
        all |= draw_constant();
    }
    if (t->kind != BRIDGE_ENUM)
        change_say("]");
    memcpy(to, &all, t->size);
}

static void draw_text(uint8_t *to, uint32_t most)
{
    const uint32_t len = change_pick(most + 1);

    change_get()->reach[1] += len < most;
    if (!change_get()->mutant)
        memset(to, 0, most);
    change_say("\"");
    for (uint32_t i = 0; i < len; i++) {
        to[i] = (uint8_t)('a' + change_pick(26));
        change_say("%c", to[i]);
    }
    change_say("\"");
}

void change_draw_inner(uint8_t *to)
{
    const uint32_t named = change_pick(8);

    change_say("{");
    if (named & 1) {
        to[0] = (uint8_t)change_pick(100);
        to[1] = 0;
        change_say("\"x\":%u", to[0]);
    }
    if (named & 2) {
        to[2] = (uint8_t)change_pick(256);
        change_say("%s\"y\":%u", named & 1 ? "," : "", to[2]);
    }
    if (named & 4) {
        change_say("%s\"z\":", named & 3 ? "," : "");
        draw_text(to + 3, 4);
    }
    change_say("}");
}

void change_draw_field(const fake_field_t *f)
{
    change_t *c = change_get();
    uint8_t *to = c->now + f->offset;

    if (f->kind == BRIDGE_FIELD_CHAR && f->count && change_pick(2))
        draw_text(to, f->count);
    else
        change_draw_items(f, to);
}
