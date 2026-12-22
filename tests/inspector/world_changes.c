/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "world_fake.h"

constexpr int64_t FAKE_TICK_NOW = 7;
constexpr uint32_t FAKE_TICK_CHANGED = 4;

static int64_t read_tick(void *ud)
{
    return (*(int *)ud == FAKE_TICK ? -1 : FAKE_TICK_NOW);
}

static int read_changes(void *ud, uint32_t since, bridge_changed_t *out,
    int max)
{
    int fault = *(int *)ud;
    const bridge_changed_t changes[] = {
        { 0, fault == FAKE_CHANGE_TYPE ? 12U : 6U }, { 0, 8 },
        { 1, BRIDGE_CHANGED_ROWS }, { 1, 3 } };
    int n = since > FAKE_TICK_CHANGED ? 0 : 4;

    if (fault == FAKE_CHANGES)
        return (-1);
    memcpy(out, changes, (size_t)(n < max ? n : max) * sizeof(*out));
    return (fault == FAKE_CHANGES_MANY ? max + 1 : n);
}

void fake_add_changes(inspector_source_t *s)
{
    s->read_tick = read_tick;
    s->read_changes = *(int *)s->ud == FAKE_NO_WATCH ? nullptr : read_changes;
}
