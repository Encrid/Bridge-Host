/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "save.h"

static uint32_t find_type(void *ud, const char *name, uint32_t len)
{
    const save_world_t *w = ud;

    for (uint32_t i = 0; i < w->type_count; i++)
        if (save_is_named(w->described[i].at, name, len))
            return (i);
    return (SAVE_NONE);
}

static int64_t relay(void *ud, const bridge_relay_t *r)
{
    const save_world_t *w = ud;

    return (w->wr.relay(w->wr.ud, r));
}

static bool is_free(void *ud, uint64_t)
{
    return (save_world_fail(ud,
        "Bridge picks the id of each spawn: load with SAVE_NEW_IDS"));
}

static bool set_on(void *ud, uint64_t, uint32_t type, bool on)
{
    save_world_t *w = ud;
    const bridge_description_t *d = w->described[type].at;

    if (on)
        return (true);
    snprintf(w->why, SAVE_WHY_MOST, "a row of %.*s is off, and Bridge "
        "writes no bit of a toggle yet", (int)d->declaration.name_len,
        (const char *)d + d->declaration.name);
    return (false);
}

bool save_world_target(save_world_t *w, const save_writes_t *wr,
    save_target_t *t)
{
    if (!wr->changes)
        return (save_world_fail(w, "changes is 0, and a list holds 1 edit "
            "or more"));
    free(w->edits);
    free(w->values);
    w->wr = *wr;
    w->edit_count = 0;
    w->edits = calloc(wr->changes, sizeof(*w->edits));
    w->values = calloc((size_t)wr->changes * w->size_most + 1, 1);
    if (!w->edits || !w->values)
        return (save_world_fail(w, "no memory"));
    *t = (save_target_t){ find_type, save_world_get_type, relay, is_free,
        save_world_spawn, save_world_attach, save_world_put_text, set_on,
        save_world_flush, w };
    return (true);
}
