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
    { "game:Body", BRIDGE_STRUCT, 32, BRIDGE_TOGGLE, LINKED, 3, 0 }
};
static const uint8_t SETS[][WORLD_SET + 1] = {
    { 2, 0, 5 }, { 1, 1 }, { 4, 2, 6, 7, 8 }, { 1, 3 }, { 1, 4 },
    { 2, 9, 5 }, { 1, 10 }, { 0 }, { 1, 0 }, { 3, 11, 5, 12 },
    { 2, 13, 5 }, { 2, 14, 5 }
};
static const shape_t SHAPES[] = {
    { "same", { 0, 1, 2, 3, 4 }, 5, RELAY_SAME, 0 },
    { "less", { 0, 1, 2, 3, 4 }, 5, RELAY_LOSS, 0 },
    { "refuse", { 0, 1, 2, 3, 4 }, 5, RELAY_REFUSE, 0 },
    { "longloss", { 0, 1, 2, 3, 4 }, 5, RELAY_LONG, 0 },
    { "badloss", { 0, 1, 2, 3, 4 }, 5, RELAY_BAD, 0 },
    { "rowfail", { 0, 1, 2, 3, 4 }, 5, RELAY_ROW, 0 },
    { "notag", { 0, 2, 3, 4 }, 4, RELAY_SAME, 0 },
    { "noinv", { 0, 1, 2, 4 }, 4, RELAY_SAME, 0 },
    { "untoggle", { 5, 1, 2, 3, 4 }, 5, RELAY_SAME, 0 },
    { "bad", { 7, 1, 2, 3, 4 }, 5, RELAY_SAME, 0 },
    { "deep", { 6, 1, 2, 3, 4 }, 5, RELAY_SAME, 0 },
    { "noset", { 8, 1, 2, 3, 4 }, 5, RELAY_SAME, 0 },
    { "openloss", { 0, 1, 2, 3, 4 }, 5, RELAY_OPEN, 0 },
    { "nonames", { 0, 2, 4 }, 3, RELAY_SAME, 0 },
    { "refs", { 9, 1, 2, 3, 4 }, 5, RELAY_SAME, 0 },
    { "overlap", { 10, 1, 2, 3, 4 }, 5, RELAY_SAME, 0 },
    { "links", { 11, 1, 2, 3, 4 }, 5, RELAY_SAME, 0 }
};
constexpr uint32_t SHAPE_COUNT = sizeof(SHAPES) / sizeof(SHAPES[0]);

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

save_target_t world_get_target(world_t *w)
{
    return ((save_target_t){ world_find_type, world_get_type, world_relay,
        world_spawn, world_attach, world_put_text,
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
