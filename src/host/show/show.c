/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "host.h"

static void say_files(const config_t *c)
{
    const cfile_t *f = nullptr;

    for (uint32_t i = 0; i < c->count; i++) {
        f = &c->files[i];
        say_part("file %s", f->path);
        if (f->by >= 0)
            say_part(", named by %s:%u", c->files[f->by].path, f->by_line);
        say("%s\n", (int32_t)i == c->local ? ", the local file" : "");
    }
}

static void say_key(const config_t *c, const char *const *names,
    uint32_t depth)
{
    const keyed_t k = { names, depth };
    const shown_t how = { "", config_states_key, &k };
    found_t f = config_find(c, config_states_key, &k);

    config_say_value(c, &k, &f, &how);
}

static void say_under(const config_t *c, const char *top, const char *next)
{
    const char *key[3] = { top, next, nullptr };
    uint32_t depth = next ? 2 : 1;
    const keyed_t k = { key, depth };
    manifest_names_t names = config_names(c, &k);

    for (uint32_t i = 0; i < names.count; i++) {
        key[depth] = names.names[i];
        say_key(c, key, depth + 1);
    }
    free(names.names);
}

static void say_world(const host_t *h)
{
    const char *names[2] = { "again" };

    say_key(&h->dp.config, names, 1);
    say_under(&h->dp.config, "again", nullptr);
    for (uint32_t i = 0; i < WORLD_KEY_COUNT; i++)
        say_key(&h->dp.config, names, config_get_names(&WORLD_KEYS[i], names));
    for (uint32_t i = 0; i < BUDGET_KEY_COUNT; i++)
        say_key(&h->dp.config, names, config_get_names(&BUDGET_KEYS[i], names));
    for (uint32_t i = 0; i < h->dp.backend_count; i++)
        say_under(&h->dp.config, "backend", h->dp.held[i].name);
    say_under(&h->dp.config, "content", "start");
    say_under(&h->dp.config, "content", "arrive");
    say_under(&h->dp.config, "content", "load");
    for (uint32_t i = 0; i < h->dp.path_count; i++)
        say("content.paths: %s\n", h->dp.paths[i]);
    for (uint32_t i = 0; i < h->dp.ignore_count; i++)
        say("content.ignore: %s\n", h->dp.ignore[i]);
}

int show_config(host_t *h, bool taken)
{
    say_files(&h->dp.config);
    if (!taken)
        return (1);
    say_world(h);
    for (uint32_t k = 0; k < 2; k++)
        for (uint32_t i = 0; i < h->dp.orders[k].count; i++)
            say("%s: %s before %s\n", k ? "unload" : "order",
                h->dp.orders[k].pairs[i].before,
                h->dp.orders[k].pairs[i].after);
    for (uint32_t i = 0; i < h->dp.range_count; i++)
        say("range %u: %s, %u ids from %u\n", i, h->dp.ranges[i].module
            ? h->dp.ranges[i].module : "host", h->dp.ranges[i].count,
            h->dp.ranges[i].first);
    for (uint32_t i = 0; i < h->dp.path_count; i++)
        if (walk_path(&h->ct, i, show_module, h) < 0)
            return (1);
    return (h->counts.failed ? 1 : 0);
}
