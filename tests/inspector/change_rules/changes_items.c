/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#include <string.h>

#include "changes.h"

static void draw_number(const fake_field_t *f, uint8_t *to)
{
    const uint64_t v = change_pick(f->kind == BRIDGE_FIELD_BOOL ? 2 : 100);

    if (f->kind == BRIDGE_FIELD_BOOL)
        change_say("%s", v ? "true" : "false");
    else
        change_say("%u", (uint32_t)v);
    memcpy(to, &v, change_item_size(f));
}

static void draw_scalar(const fake_field_t *f, uint8_t *to)
{
    if (f->kind != BRIDGE_FIELD_CHAR) {
        draw_number(f, to);
        return;
    }
    *to = (uint8_t)('a' + change_pick(26));
    change_say("\"%c\"", *to);
}

static void draw_item(const fake_field_t *f, uint8_t *to)
{
    if (f->kind == BRIDGE_FIELD_STRUCT)
        change_draw_inner(to);
    else if (f->type)
        change_draw_whole(to);
    else
        draw_scalar(f, to);
}

void change_draw_items(const fake_field_t *f, uint8_t *to)
{
    change_t *c = change_get();
    const uint32_t size = change_item_size(f);
    const uint32_t count = f->count ? change_pick(f->count + 1) : 1;

    if (f->count && !c->mutant)
        memset(to, 0, (size_t)f->count * size);
    c->reach[0] += count < f->count;
    change_say(f->count ? "[" : "");
    for (uint32_t i = 0; i < count; i++) {
        change_say("%s", i ? "," : "");
        if (f->count && !change_pick(8)) {
            c->reach[2]++;
            change_say("null");
        } else {
            draw_item(f, to + (size_t)i * size);
        }
    }
    change_say(f->count ? "]" : "");
}
