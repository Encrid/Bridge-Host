/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "watch_rule.h"

uint32_t watch_random(watch_world_t *w, uint32_t most)
{
    uint64_t x = 0;

    w->state += 0x9E3779B97F4A7C15ULL;
    x = w->state;
    x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ULL;
    x = (x ^ (x >> 27)) * 0x94D049BB133111EBULL;
    return ((uint32_t)((x ^ (x >> 31)) % most));
}

void watch_change(watch_world_t *w)
{
    uint32_t count = 1 + watch_random(w, 3);
    uint32_t t = 0;

    for (uint32_t i = 0; i < count; i++) {
        t = watch_random(w, w->tables);
        w->changed[t] = w->now;
        w->made_from[t] = w->from;
        w->made_pass[t] = w->pass;
        w->pending[t] = true;
    }
    w->now++;
}

static int64_t read_tick(void *ud)
{
    return (((const watch_world_t *)ud)->now);
}

static int read_changes(void *ud, uint32_t since, bridge_changed_t *out,
    int max)
{
    const watch_world_t *w = ud;
    int n = 0;

    for (uint32_t t = 0; t < w->tables; t++) {
        if (w->changed[t] < (int64_t)since)
            continue;
        if (n < max)
            out[n] = (bridge_changed_t){ t + 1, BRIDGE_CHANGED_ROWS };
        n++;
    }
    return (n);
}

bool watch_open(watch_world_t *w, uint64_t seed)
{
    char why[INSPECTOR_WHY_MOST] = "";
    inspector_config_t c = {};

    w->state = seed;
    w->seed = seed;
    w->tables = 1 + watch_random(w, WATCH_TABLES_MOST);
    w->page = 1 + watch_random(w, 4);
    for (uint32_t t = 0; t < WATCH_TABLES_MOST; t++)
        w->changed[t] = -1;
    w->source = rpc_get_source(&w->fault, "full");
    fake_add_world(&w->source);
    w->source.ud = w;
    w->source.read_tick = read_tick;
    w->source.read_changes = read_changes;
    c = (inspector_config_t){ &w->source, 256, w->tables
        + watch_random(w, 4), w->page, RPC_TEXT_MOST, RPC_TEXT_MOST, 0,
        nullptr };
    w->in = inspector_open(&c, why);
    return (w->in != nullptr);
}
