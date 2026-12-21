/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include <stdio.h>

#include "world_fake.h"

static const bridge_system_row_t SYSTEMS[] = {
    { "game:core@1.0.0", "move", "update", 0, 2, 1, 1 },
    { "game:core@1.0.0", "on_hit", nullptr, BRIDGE_ON_ENTER | BRIDGE_ON_LEAVE,
        1, 0, 1 },
    { "game:ai@1.0.0", "think", "update", 0, 3, 2, 3 },
    { "game:ai@1.0.0", "on_say", nullptr, BRIDGE_ON_MESSAGE, 1, 0, 1 }
};
static const bridge_system_row_t SWAPPED[] = {
    { "game:ai@1.0.0", "think", "update", 0, 3, 2, 3 },
    { "game:core@1.0.0", "on_hit", nullptr, BRIDGE_ON_ENTER | BRIDGE_ON_LEAVE,
        1, 0, 1 },
    { "game:core@1.0.0", "move", "update", 0, 2, 1, 1 },
    { "game:ai@1.0.0", "on_say", nullptr, BRIDGE_ON_MESSAGE, 1, 0, 1 }
};
static const bridge_system_term_t TERMS[] = {
    { 0, BRIDGE_WRITE, BRIDGE_AND, 0 }, { 7, BRIDGE_READ, BRIDGE_OPTIONAL, 0 },
    { 1, BRIDGE_READ, BRIDGE_NOT, 0 },
    { 0, BRIDGE_READ, BRIDGE_CHANGED, 0 }, { 3, BRIDGE_READ, BRIDGE_OR, 0 },
    { 9, BRIDGE_READ, BRIDGE_OR, 0 },
    { 10, BRIDGE_READ, BRIDGE_AND, 0 }
};
static const uint32_t FIRST[] = { 0, 2, 3, 6, 7 };

static int list_systems(void *ud, bridge_system_row_t *out, int max)
{
    int fault = *(int *)ud;
    int n = max < 4 ? max : 4;

    if (fault == FAKE_SYSTEMS)
        return (-1);
    memcpy(out, fault == FAKE_SYSTEMS_SWAP ? SWAPPED : SYSTEMS,
        (size_t)n * sizeof(*out));
    return (fault == FAKE_SYSTEMS_MANY ? max + 1 : 4);
}

static int system_terms(void *ud, uint32_t system, bridge_system_term_t *out,
    int max)
{
    int fault = *(int *)ud;
    int n = (int)(FIRST[system + 1] - FIRST[system]);

    if (fault == FAKE_TERMS)
        return (-1);
    n = n < max ? n : max;
    memcpy(out, TERMS + FIRST[system], (size_t)n * sizeof(*out));
    out[0].oper = fault == FAKE_TERM_OPER ? 8 : out[0].oper;
    out[0].access = fault == FAKE_TERM_ACCESS ? 3 : out[0].access;
    out[0].type = fault == FAKE_TERM_TYPE ? 99 : out[0].type;
    return (fault == FAKE_TERMS_MANY ? max + 1 : n);
}

static int system_after(void *ud, uint32_t system, uint32_t *out, int max)
{
    int fault = *(int *)ud;

    if (fault == FAKE_AFTER)
        return (-1);
    if (system == 2 && max > 0)
        out[0] = 0;
    if (fault == FAKE_AFTER_MANY)
        return (max + 1);
    return (system == 2);
}

static int spawn(void *ud, const char *identity, uint64_t *ids,
    uint32_t count)
{
    printf("spawn as %s: %u\n", identity, count);
    for (uint32_t i = 0; i < count; i++)
        ids[i] = 100 + i;
    return (*(int *)ud == FAKE_SPAWN);
}

void fake_add_systems(inspector_source_t *s)
{
    int fault = *(int *)s->ud;

    s->list_systems = fault == FAKE_NO_SYSTEMS ? nullptr : list_systems;
    s->system_terms = fault == FAKE_NO_TERMS ? nullptr : system_terms;
    s->system_after = system_after;
    s->match = fault == FAKE_NO_MATCH ? nullptr : fake_match;
    s->set_system = fault == FAKE_NO_SWITCH ? nullptr : fake_set_system;
    s->system_on = fake_system_on;
    s->spawn = fault == FAKE_NO_WRITE ? nullptr : spawn;
}
