/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "world.h"

static const char *const LOSSES[] = { "", "'game:Body.at.z', 'game:Body.hp'",
    "", "", "game:Body.at.z", "", "'game:Body.at.z" };

static int64_t give_lost(const bridge_relay_t *r, enum world_relay mode)
{
    const char *text = LOSSES[mode];

    if (mode == RELAY_LONG)
        return (300);
    if (r->lost.at)
        memcpy(r->lost.at, text, strlen(text) + 1);
    return ((int64_t)strlen(text));
}

static bool is_refused(const world_t *w, const bridge_relay_t *r,
    const char *name)
{
    if (w->refuse == 14 && !r->lost.at && !strcmp(name, "game:Bag"))
        return (true);
    return (w->refuse == 12 + !!r->lost.at && !strcmp(name, "game:Vec3"));
}

int64_t world_relay(void *ud, const bridge_relay_t *r)
{
    world_t *w = ud;
    save_type_t was = { r->was, r->was_count, 0 };
    enum world_relay mode = RELAY_SAME;

    if (!strcmp(show_name(&was), "game:Body"))
        mode = w->relay;
    if (r->lost.at && !w->quiet)
        printf("probe %s: %u descriptions, %u bytes into %llu\n",
            show_name(&was), r->was_count, r->len,
            (unsigned long long)r->out.len);
    if (is_refused(w, r, show_name(&was)))
        return (-1);
    if (mode == RELAY_REFUSE || (mode == RELAY_ROW && !r->lost.at
        && w->counts[world_find_type(w, "game:Body", 9)]))
        return (-1);
    memset(r->out.at, 0, r->out.len);
    memcpy(r->out.at, r->bytes, r->len < r->out.len ? r->len : r->out.len);
    return (give_lost(r, mode));
}

const save_type_t *world_get_type(void *ud, uint32_t type)
{
    static bridge_buffer_t spoilt;
    static save_type_t one;
    world_t *w = ud;

    spoilt = w->sets[0][0];
    spoilt.at = w->refuse == 9 ? nullptr : spoilt.at;
    spoilt.at = (uint8_t *)spoilt.at + 4 * (w->refuse == 11);
    spoilt.len = w->refuse == 7 ? 8 : spoilt.len;
    spoilt.len += w->refuse == 8 ? 1ULL << 32 : 0;
    one = (save_type_t){ &spoilt, w->refuse != 10, 0 };
    if (w->refuse < 6 || w->refuse > 11 || type)
        return (&w->types[type]);
    return (w->refuse == 6 ? nullptr : &one);
}

bool world_finish(void *)
{
    return (true);
}
