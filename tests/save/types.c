/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world.h"

static const save_field_t BODY[] = {
    { "at.x", nullptr, 0, 1, BRIDGE_FIELD_FLOAT, 0 },
    { "at.y", nullptr, 4, 1, BRIDGE_FIELD_FLOAT, 0 },
    { "at.z", nullptr, 8, 1, BRIDGE_FIELD_FLOAT, 0 },
    { "hp", nullptr, 12, 1, BRIDGE_FIELD_INT32, 0 }
};
static const save_field_t BODY_LESS[] = {
    { "hp", nullptr, 0, 1, BRIDGE_FIELD_INT32, 0 },
    { "at.y", nullptr, 4, 1, BRIDGE_FIELD_FLOAT, 0 },
    { "mp", nullptr, 8, 1, BRIDGE_FIELD_INT32, 0 },
    { "at.x", nullptr, 12, 1, BRIDGE_FIELD_FLOAT, 0 }
};
static const save_field_t BODY_FLOAT[] = {
    { "at.x", nullptr, 0, 1, BRIDGE_FIELD_FLOAT, 0 },
    { "hp", nullptr, 4, 1, BRIDGE_FIELD_FLOAT, 0 }
};
static const save_field_t NAME[] = {
    { "text", nullptr, 0, 1, BRIDGE_FIELD_TEXT, 0 },
    { "mood", "game:Mood", 16, 1, BRIDGE_FIELD_ENUM, 0 },
    { "flag", nullptr, 21, 1, BRIDGE_FIELD_UINT8, 0 },
    { "small", "game:Small", 20, 1, BRIDGE_FIELD_ENUM, 1 },
    { "mid", "game:Mid", 22, 1, BRIDGE_FIELD_BITMASK, 2 }
};
static const save_field_t NAME_FEEL[] = {
    { "text", nullptr, 0, 1, BRIDGE_FIELD_TEXT, 0 },
    { "mood", "game:Feeling", 16, 1, BRIDGE_FIELD_ENUM, 0 },
    { "flag", nullptr, 21, 1, BRIDGE_FIELD_UINT8, 0 },
    { "small", "game:Small", 20, 1, BRIDGE_FIELD_ENUM, 1 },
    { "mid", "game:Mid", 22, 1, BRIDGE_FIELD_BITMASK, 2 }
};
static const save_field_t NAME_MOOX[] = {
    { "text", nullptr, 0, 1, BRIDGE_FIELD_TEXT, 0 },
    { "mood", "game:Moox", 16, 1, BRIDGE_FIELD_ENUM, 0 },
    { "flag", nullptr, 21, 1, BRIDGE_FIELD_UINT8, 0 },
    { "small", "game:Small", 20, 1, BRIDGE_FIELD_ENUM, 1 },
    { "mid", "game:Mid", 22, 1, BRIDGE_FIELD_BITMASK, 2 }
};
static const save_field_t NAME_WIDE[] = {
    { "text", nullptr, 0, 1, BRIDGE_FIELD_TEXT, 0 },
    { "mood", "game:Mood", 16, 1, BRIDGE_FIELD_ENUM, 0 },
    { "flag", nullptr, 22, 1, BRIDGE_FIELD_UINT8, 0 },
    { "small", "game:Small", 20, 1, BRIDGE_FIELD_ENUM, 2 },
    { "mid", "game:Mid", 24, 1, BRIDGE_FIELD_BITMASK, 2 }
};
static const save_field_t INV_LONG[] = {
    { "slots", nullptr, 0, 6, BRIDGE_FIELD_UINT32, 0 }
};
static const save_field_t INV[] = {
    { "slots", nullptr, 0, 4, BRIDGE_FIELD_UINT32, 0 }
};
static const save_field_t INV_SHORT[] = {
    { "slots", nullptr, 0, 2, BRIDGE_FIELD_UINT32, 0 }
};
static const save_field_t CLOCK[] = {
    { "tick", nullptr, 0, 1, BRIDGE_FIELD_UINT64, 0 }
};
static const save_type_t TYPES[] = {
    { "game:Body", BODY, BRIDGE_STRUCT, BRIDGE_TOGGLE, 16, 4 },
    { "game:Tag", nullptr, BRIDGE_TAG, BRIDGE_TABLE, 0, 0 },
    { "game:Name", NAME, BRIDGE_STRUCT, BRIDGE_SPARSE_SET, 24, 5 },
    { "game:Inv", INV, BRIDGE_STRUCT, BRIDGE_TABLE, 16, 1 },
    { "game:Clock", CLOCK, BRIDGE_STRUCT, BRIDGE_SINGLETON, 8, 1 },
    { "game:Body", BODY_LESS, BRIDGE_STRUCT, BRIDGE_TOGGLE, 16, 4 },
    { "game:Body", BODY_FLOAT, BRIDGE_STRUCT, BRIDGE_TABLE, 8, 2 },
    { "game:Inv", INV_SHORT, BRIDGE_STRUCT, BRIDGE_TABLE, 8, 1 },
    { "game:Tag", nullptr, BRIDGE_STRUCT, BRIDGE_TABLE, 0, 0 },
    { "game:Name", NAME_FEEL, BRIDGE_STRUCT, BRIDGE_SPARSE_SET, 24, 5 },
    { "game:Name", NAME_MOOX, BRIDGE_STRUCT, BRIDGE_SPARSE_SET, 24, 5 },
    { "game:Inv", INV_LONG, BRIDGE_STRUCT, BRIDGE_TABLE, 24, 1 },
    { "game:Name", NAME_WIDE, BRIDGE_STRUCT, BRIDGE_SPARSE_SET, 28, 5 }
};
static const char *const VARIANTS[] = {
    "same", "less", "float", "short", "notag", "tagstruct", "moodlen",
    "moodname", "long", "noinv", "smallwide"
};
constexpr uint32_t VARIANT_COUNT = sizeof(VARIANTS) / sizeof(VARIANTS[0]);
static const uint8_t SHAPES[][WORLD_TYPES] = {
    { 0, 1, 2, 3, 4 }, { 5, 1, 2, 3, 4 }, { 6, 1, 2, 3, 4 },
    { 0, 1, 2, 7, 4 }, { 0, 2, 3, 4, 9 }, { 0, 8, 2, 3, 4 },
    { 0, 1, 9, 3, 4 }, { 0, 1, 10, 3, 4 }, { 0, 1, 2, 11, 4 },
    { 0, 1, 2, 4, 99 }, { 0, 1, 12, 3, 4 }
};

bool world_shape(world_t *w, const char *variant)
{
    uint32_t v = 0;

    while (v < VARIANT_COUNT && strcmp(VARIANTS[v], variant))
        v++;
    if (v == VARIANT_COUNT)
        return (false);
    w->type_count = WORLD_TYPES - (SHAPES[v][4] > 8);
    for (uint32_t i = 0; i < w->type_count; i++)
        w->types[i] = &TYPES[SHAPES[v][i]];
    return (true);
}

static bool world_finish(void *)
{
    return (true);
}

save_target_t world_get_target(world_t *w)
{
    return ((save_target_t){ world_find_type, world_get_type, world_is_free,
        world_spawn, world_attach, world_put_text, world_set_on, world_finish,
        w });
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

const save_type_t *world_get_type(void *ud, uint32_t type)
{
    return (((world_t *)ud)->types[type]);
}
