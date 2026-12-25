/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world.h"

static const fake_field_t VEC3[] = {
    { "x", BRIDGE_FIELD_FLOAT, 0, 0, nullptr },
    { "y", BRIDGE_FIELD_FLOAT, 4, 0, nullptr },
    { "z", BRIDGE_FIELD_FLOAT, 8, 0, nullptr }
};
static const fake_field_t BODY[] = {
    { "at", BRIDGE_FIELD_STRUCT, 0, 0, "game:Vec3" },
    { "hp", BRIDGE_FIELD_INT32, 12, 0, nullptr }
};
static const fake_field_t AIMED[] = {
    { "at", BRIDGE_FIELD_STRUCT, 0, 0, "game:Vec3" },
    { "hp", BRIDGE_FIELD_INT32, 12, 0, nullptr },
    { "target", BRIDGE_FIELD_REF_KEEP, 16, 0, nullptr },
    { "aim", BRIDGE_FIELD_STRUCT, 24, 0, "game:Aim" }
};
static const fake_field_t AIM[] = {
    { "at", BRIDGE_FIELD_REF_CLEAR, 0, 0, nullptr }
};
static const fake_field_t OVER[] = {
    { "pair", BRIDGE_FIELD_UINT8, 24, 2, nullptr },
    { "at", BRIDGE_FIELD_STRUCT, 0, 0, "game:Vec3" },
    { "hp", BRIDGE_FIELD_INT32, 12, 0, nullptr },
    { "far", BRIDGE_FIELD_REF_KEEP, 8, 0, nullptr },
    { "near", BRIDGE_FIELD_REF_CLEAR, 16, 0, nullptr }
};
static const fake_field_t LINKED[] = {
    { "at", BRIDGE_FIELD_STRUCT, 0, 0, "game:Vec3" },
    { "hp", BRIDGE_FIELD_INT32, 12, 0, nullptr },
    { "links", BRIDGE_FIELD_REF_CASCADE, 16, 2, nullptr }
};
static const fake_field_t NAME[] = {
    { "text", BRIDGE_FIELD_TEXT, 0, 0, nullptr },
    { "mood", BRIDGE_FIELD_ENUM, 8, 0, "game:Mood" },
    { "small", BRIDGE_FIELD_ENUM, 12, 0, "game:Small" },
    { "flag", BRIDGE_FIELD_UINT8, 13, 0, nullptr },
    { "mid", BRIDGE_FIELD_BITMASK, 14, 0, "game:Mid" }
};
static const fake_field_t INV[] = {
    { "slots", BRIDGE_FIELD_UINT32, 0, 4, nullptr }
};
static const fake_field_t CLOCK[] = {
    { "tick", BRIDGE_FIELD_UINT64, 0, 0, nullptr }
};
static const fake_field_t DEEP[] = {
    { "next", BRIDGE_FIELD_STRUCT, 0, 0, "game:Deep" },
    { "tail", BRIDGE_FIELD_UINT32, 12, 0, nullptr }
};
static const fake_field_t BAG[] = {
    { "steps", BRIDGE_FIELD_LIST, 0, 2, "uint16_t" },
    { "spots", BRIDGE_FIELD_LIST, 12, 1, "game:Vec3" },
    { "label", BRIDGE_FIELD_TEXT, 32, 0, nullptr }
};
static const fake_field_t BAG_WIDE[] = {
    { "steps", BRIDGE_FIELD_LIST, 0, 1, "uint32_t" },
    { "spots", BRIDGE_FIELD_LIST, 12, 1, "game:Vec3" },
    { "label", BRIDGE_FIELD_TEXT, 32, 0, nullptr }
};
static const fake_field_t BAG_LOST[] = {
    { "spots", BRIDGE_FIELD_LIST, 12, 1, "game:Vec3" }
};
static const fake_field_t BAG_ROOMLESS[] = {
    { "steps", BRIDGE_FIELD_LIST, 0, 0, "uint16_t" }
};
static const fake_field_t BAG_PAST[] = {
    { "steps", BRIDGE_FIELD_LIST, 36, 2, "uint16_t" }
};
static const fake_field_t BAG_SHIFT[] = {
    { "steps", BRIDGE_FIELD_LIST, 10, 1, "uint8_t" },
    { "more", BRIDGE_FIELD_LIST, 20, 1, "uint8_t" }
};
static const fake_field_t BAG_TURNED[] = {
    { "label", BRIDGE_FIELD_TEXT, 32, 0, nullptr },
    { "steps", BRIDGE_FIELD_LIST, 0, 2, "uint16_t" },
    { "spots", BRIDGE_FIELD_LIST, 12, 1, "game:Vec3" }
};
static const fake_field_t PLAIN[] = {
    { "at", BRIDGE_FIELD_STRUCT, 0, 0, "game:Vec3" },
    { "hp", BRIDGE_FIELD_INT32, 12, 0, nullptr },
    { "target", BRIDGE_FIELD_UINT64, 16, 0, nullptr },
    { "aim", BRIDGE_FIELD_STRUCT, 24, 0, "game:Aim" }
};
static const fake_field_t AIM_PLAIN[] = {
    { "at", BRIDGE_FIELD_UINT64, 0, 0, nullptr }
};
static const fake_field_t OVER_FIRST[] = {
    { "far", BRIDGE_FIELD_REF_KEEP, 8, 0, nullptr },
    { "pair", BRIDGE_FIELD_UINT8, 24, 2, nullptr },
    { "at", BRIDGE_FIELD_STRUCT, 0, 0, "game:Vec3" },
    { "hp", BRIDGE_FIELD_INT32, 12, 0, nullptr },
    { "near", BRIDGE_FIELD_REF_CLEAR, 16, 0, nullptr }
};
static const fake_field_t BAD_KIND[] = {
    { "hp", (enum bridge_field_kind)(BRIDGE_FIELD_LIST + 1), 0, 0, nullptr }
};
static const fake_type_t TYPES[] = {
    { "game:Body", BRIDGE_STRUCT, 16, BRIDGE_TOGGLE, BODY, 2, 0 },
    { "game:Tag", BRIDGE_TAG, 0, BRIDGE_TABLE, nullptr, 0, 0 },
    { "game:Name", BRIDGE_STRUCT, 16, BRIDGE_SPARSE_SET, NAME, 5, 0 },
    { "game:Inv", BRIDGE_STRUCT, 16, BRIDGE_TABLE, INV, 1, 0 },
    { "game:Clock", BRIDGE_STRUCT, 8, BRIDGE_SINGLETON, CLOCK, 1, 0 },
    { "game:Vec3", BRIDGE_STRUCT, 12, BRIDGE_TABLE, VEC3, 3, 0 },
    { "game:Mood", BRIDGE_ENUM, 4, BRIDGE_TABLE, nullptr, 0, 0 },
    { "game:Small", BRIDGE_ENUM, 1, BRIDGE_TABLE, nullptr, 0, 0 },
    { "game:Mid", BRIDGE_BITMASK, 2, BRIDGE_TABLE, nullptr, 0, 0 },
    { "game:Body", BRIDGE_STRUCT, 16, BRIDGE_TABLE, BODY, 2, 0 },
    { "game:Deep", BRIDGE_STRUCT, 16, BRIDGE_TABLE, DEEP, 2, 0 },
    { "game:Body", BRIDGE_STRUCT, 32, BRIDGE_TOGGLE, AIMED, 4, 0 },
    { "game:Aim", BRIDGE_STRUCT, 8, BRIDGE_TABLE, AIM, 1, 0 },
    { "game:Body", BRIDGE_STRUCT, 32, BRIDGE_TOGGLE, OVER, 5, 0 },
    { "game:Bag", BRIDGE_STRUCT, 40, BRIDGE_TABLE, BAG, 3, 0 },
    { "game:Bag", BRIDGE_STRUCT, 40, BRIDGE_TABLE, BAG_WIDE, 3, 0 },
    { "game:Bag", BRIDGE_STRUCT, 40, BRIDGE_TABLE, BAG_LOST, 1, 0 },
    { "game:Bag", BRIDGE_STRUCT, 40, BRIDGE_TABLE, BAG_ROOMLESS, 1, 0 },
    { "game:Bag", BRIDGE_STRUCT, 40, BRIDGE_TABLE, BAG_PAST, 1, 0 },
    { "game:Bag", BRIDGE_STRUCT, 40, BRIDGE_TABLE, BAG_SHIFT, 2, 0 },
    { "game:Body", BRIDGE_STRUCT, 16, BRIDGE_TOGGLE, BAD_KIND, 1, 0 },
    { "game:Body", BRIDGE_STRUCT, 32, BRIDGE_TOGGLE, LINKED, 3, 0 },
    { "game:Body", BRIDGE_STRUCT, 32, BRIDGE_TOGGLE, PLAIN, 4, 0 },
    { "game:Aim", BRIDGE_STRUCT, 8, BRIDGE_TABLE, AIM_PLAIN, 1, 0 },
    { "game:Body", BRIDGE_STRUCT, 32, BRIDGE_TOGGLE, OVER_FIRST, 5, 0 },
    { "game:Bag", BRIDGE_STRUCT, 40, BRIDGE_TABLE, BAG_TURNED, 3, 0 }
};
static const uint8_t SETS[][WORLD_SET + 1] = {
    { 2, 0, 5 }, { 1, 1 }, { 4, 2, 6, 7, 8 }, { 1, 3 }, { 1, 4 },
    { 2, 9, 5 }, { 1, 10 }, { 0 }, { 1, 0 }, { 3, 11, 5, 12 },
    { 2, 13, 5 }, { 2, 14, 5 }, { 2, 15, 5 }, { 1, 16 }, { 1, 17 },
    { 1, 18 }, { 1, 19 }, { 1, 20 }, { 2, 21, 5 }, { 3, 22, 5, 23 },
    { 2, 24, 5 }, { 2, 25, 5 }
};
static const shape_t SHAPES[] = {
    { "same", { 0, 1, 2, 3, 4 }, 5, RELAY_SAME, {} },
    { "less", { 0, 1, 2, 3, 4 }, 5, RELAY_LOSS, {} },
    { "refuse", { 0, 1, 2, 3, 4 }, 5, RELAY_REFUSE, {} },
    { "longloss", { 0, 1, 2, 3, 4 }, 5, RELAY_LONG, {} },
    { "badloss", { 0, 1, 2, 3, 4 }, 5, RELAY_BAD, {} },
    { "rowfail", { 0, 1, 2, 3, 4 }, 5, RELAY_ROW, {} },
    { "notag", { 0, 2, 3, 4 }, 4, RELAY_SAME, {} },
    { "noinv", { 0, 1, 2, 4 }, 4, RELAY_SAME, {} },
    { "untoggle", { 5, 1, 2, 3, 4 }, 5, RELAY_SAME, {} },
    { "bad", { 7, 1, 2, 3, 4 }, 5, RELAY_SAME, {} },
    { "deep", { 6, 1, 2, 3, 4 }, 5, RELAY_SAME, {} },
    { "noset", { 8, 1, 2, 3, 4 }, 5, RELAY_SAME, {} },
    { "openloss", { 0, 1, 2, 3, 4 }, 5, RELAY_OPEN, {} },
    { "nonames", { 0, 2, 4 }, 3, RELAY_SAME, {} },
    { "refs", { 9, 1, 2, 3, 4 }, 5, RELAY_SAME, {} },
    { "overlap", { 10, 1, 2, 3, 4 }, 5, RELAY_SAME, {} },
    { "lists", { 0, 1, 2, 3, 4, 11 }, 6, RELAY_SAME, {} },
    { "widelists", { 0, 1, 2, 3, 4, 12 }, 6, RELAY_SAME, {} },
    { "lostitem", { 0, 1, 2, 3, 4, 13 }, 6, RELAY_SAME, {} },
    { "roomless", { 0, 1, 2, 3, 4, 14 }, 6, RELAY_SAME, {} },
    { "pastlist", { 0, 1, 2, 3, 4, 15 }, 6, RELAY_SAME, {} },
    { "shiftlists", { 0, 1, 2, 3, 4, 16 }, 6, RELAY_SAME, {} },
    { "turnlists", { 0, 1, 2, 3, 4, 21 }, 6, RELAY_SAME, {} },
    { "badkind", { 17, 1, 2, 3, 4 }, 5, RELAY_SAME, {} },
    { "links", { 18, 1, 2, 3, 4 }, 5, RELAY_SAME, {} },
    { "plain", { 19, 1, 2, 3, 4 }, 5, RELAY_SAME, {} },
    { "overfirst", { 20, 1, 2, 3, 4 }, 5, RELAY_SAME, {} }
};
constexpr uint32_t SHAPE_COUNT = sizeof(SHAPES) / sizeof(SHAPES[0]);
static const char *const CHANGES[] = { "same", "tagged", "inved", "swapped",
    "fit", "moved" };
constexpr uint32_t CHANGE_COUNT = sizeof(CHANGES) / sizeof(CHANGES[0]);

static void put_type(world_t *w, uint32_t i, uint32_t key)
{
    const uint8_t *set = SETS[key];

    for (uint32_t k = 0; k < set[0]; k++)
        w->sets[i][k] = (bridge_buffer_t){ w->room[i][k],
            fake_describe(&TYPES[set[k + 1]], w->room[i][k]) };
    w->types[i] = (save_type_t){ w->sets[i], set[0], 0 };
}

bool world_shape(world_t *w, const char *variant)
{
    const shape_t *s = SHAPES;

    while (s < SHAPES + SHAPE_COUNT && strcmp(s->name, variant))
        s++;
    if (s == SHAPES + SHAPE_COUNT)
        return (false);
    w->type_count = s->count;
    w->relay = s->relay;
    for (uint32_t i = 0; i < w->type_count; i++)
        put_type(w, i, s->keys[i]);
    return (true);
}

enum setup_change world_find_change(const char *name)
{
    uint32_t k = 1;

    while (k < CHANGE_COUNT && strcmp(CHANGES[k], name))
        k++;
    return (k < CHANGE_COUNT ? (enum setup_change)k : CHANGE_NONE);
}

save_target_t world_get_target(world_t *w)
{
    return ((save_target_t){ world_find_type, world_get_type, world_relay,
        world_spawn, world_attach,
        world_set_on, world_finish, w });
}

bool world_set_on(void *ud, uint64_t id, uint32_t type, bool on)
{
    world_t *w = ud;
    uint32_t r = 0;

    while (r < w->counts[type] && w->rows[type][r].id != id)
        r++;
    if (w->refuse == 5 || r == w->counts[type])
        return (false);
    w->rows[type][r].on = on;
    return (true);
}
