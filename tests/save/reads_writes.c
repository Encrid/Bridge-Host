/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "reads.h"

static int spawn(void *ud, const char *identity, uint64_t *ids,
    uint32_t count)
{
    writer_t *wr = ud;

    wr->spawns++;
    if (wr->fault & WRITE_SPAWN
        || (wr->fault & WRITE_SPAWN_SECOND && wr->spawns == 2))
        return (1);
    ids[0] = 100 + wr->next++;
    printf("spawn %s %u: %llu\n", identity, count,
        (unsigned long long)ids[0]);
    return (0);
}

static int64_t alloc(void *ud, const char *, const void *bytes,
    uint32_t len)
{
    writer_t *wr = ud;
    uint32_t at = wr->mirror.used;

    if (wr->fault & WRITE_ALLOC)
        return (-1);
    memcpy(wr->mirror.arena + at, bytes, len);
    wr->mirror.used += len;
    printf("alloc '%.*s' at %u\n", (int)len, (const char *)bytes, at);
    return (at);
}

static void apply(writer_t *wr, const bridge_edit_t *e)
{
    if (e->kind == BRIDGE_EDIT_TOGGLE)
        printf("toggle %llu type %u: %s\n", (unsigned long long)e->id,
            e->type, e->value ? "on" : "off");
    else
        mirror_attach(&wr->mirror, e->id, e->type, e->value);
}

static int write_list(void *ud, const char *, const bridge_edit_t *edits,
    uint32_t count)
{
    writer_t *wr = ud;

    printf("write %u edits\n", count);
    wr->lists++;
    if (wr->fault & WRITE_LIST
        || (wr->fault & WRITE_LIST_FIFTH && wr->lists == 5))
        return (1);
    for (uint32_t i = 0; i < count; i++)
        apply(wr, &edits[i]);
    return (0);
}

save_writes_t writer_get_writes(writer_t *wr, uint32_t changes)
{
    return ((save_writes_t){ spawn, alloc, write_list, mirror_relay, wr,
        "game", changes, 0 });
}
