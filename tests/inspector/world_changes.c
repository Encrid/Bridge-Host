/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world_fake.h"

constexpr int64_t FAKE_TICK_NOW = 7;
constexpr int64_t FAKE_TICK_AFTER = 9;
constexpr uint32_t FAKE_TICK_CHANGED = 4;
constexpr uint32_t FAKE_TICK_BETWEEN = 8;

static int64_t read_tick(void *ud)
{
    int fault = *(int *)ud;

    if (fault == FAKE_TICK)
        return (-1);
    return (fault == FAKE_TICK_LATER ? FAKE_TICK_AFTER : FAKE_TICK_NOW);
}

static int count_changes(int fault, uint32_t since, int *first)
{
    int later = fault == FAKE_TICK_LATER && since <= FAKE_TICK_BETWEEN;

    *first = since > FAKE_TICK_CHANGED ? 4 : 0;
    return (4 - *first + later);
}

static int read_changes(void *ud, uint32_t since, bridge_changed_t *out,
    int max)
{
    int fault = *(int *)ud;
    const bridge_changed_t changes[] = {
        { 0, fault == FAKE_CHANGE_TYPE ? 12U : 6U }, { 0, 8 },
        { 1, BRIDGE_CHANGED_ROWS }, { 1, 3 }, { 2, BRIDGE_CHANGED_ROWS } };
    int first = 0;
    int n = count_changes(fault, since, &first);

    if (fault == FAKE_CHANGES)
        return (-1);
    memcpy(out, changes + first, (size_t)(n < max ? n : max) * sizeof(*out));
    return (fault == FAKE_CHANGES_MANY ? max + 1 : n);
}

void fake_add_changes(inspector_source_t *s)
{
    s->read_tick = read_tick;
    s->read_changes = *(int *)s->ud == FAKE_NO_WATCH ? nullptr : read_changes;
}
