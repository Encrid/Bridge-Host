/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "world_fake.h"

int fake_read_messages(void *ud, uint32_t type, void *out, uint32_t len)
{
    static const fake_hit_t hits[] = {
        { 5, 1.5F, 2, 5, { 1, -2 }, "ab", { -7, 300 }, true, 200, {}, 0.5,
            UINT64_MAX },
        { 0, 0.25F, 9, 0, { 0, 0 }, "", { 0, 0 }, false, 0, {}, 0, 0 }
    };
    int fault = *(int *)ud;
    int count = 2 + (out && fault == FAKE_MESSAGES_CHANGE);

    if (fault == FAKE_MESSAGES)
        return (-1);
    if (type != FAKE_HIT)
        return (type < FAKE_TYPES ? 0 : -1);
    memcpy(out, hits, len < sizeof(hits) ? len : sizeof(hits));
    return (count);
}

static void put_hit(const char *identity, const bridge_edit_t *e)
{
    fake_hit_t h = {};

    memcpy(&h, e->value, sizeof(h));
    printf("write as %s: kind %d, type %u, id %llu: target %llu, "
        "power %g, mode %d, flags %u, at %g %g, code %.4s, steps %d %d, "
        "ok %d\n", identity, (int)e->kind, e->type,
        (unsigned long long)e->id, (unsigned long long)h.target,
        (double)h.power, h.mode, h.flags, (double)h.at[0],
        (double)h.at[1], h.code, h.steps[0], h.steps[1], (int)h.ok);
    printf("write more: tier %u, ratio %g, big %llu\n", h.tier, h.ratio,
        (unsigned long long)h.big);
}

static void put_bytes(const char *identity, const bridge_edit_t *e)
{
    const fake_type_t *t = fake_find(nullptr, e->type, 0);
    const uint8_t *bytes = e->value;

    printf("write as %s: kind %d, type %u, id %llu:", identity, (int)e->kind,
        e->type, (unsigned long long)e->id);
    for (uint32_t i = 0; bytes && t && i < t->size; i++)
        printf(" %02x", bytes[i]);
    printf("%s\n", bytes ? "" : " no value");
}

int fake_write(void *ud, const char *identity, const bridge_edit_t *edits,
    uint32_t count)
{
    for (uint32_t i = 0; i < count; i++) {
        if (edits[i].type == FAKE_HIT && edits[i].value)
            put_hit(identity, &edits[i]);
        else
            put_bytes(identity, &edits[i]);
    }
    if (*(int *)ud == FAKE_SKIP)
        return (BRIDGE_WRITE_SKIPPED);
    return (*(int *)ud == FAKE_WRITE);
}
