/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>

#include "manifest_inside.h"

static void put_names(bridge_module_config_t *cfg, const char *key,
    const manifest_names_t *got, bool none)
{
    if (key[0] == 'r') {
        cfg->read = got->names;
        cfg->read_count = got->count;
    } else if (key[0] == 'w') {
        cfg->write = got->names;
        cfg->write_count = got->count;
    } else {
        cfg->losses = got->names;
        cfg->loss_count = none ? BRIDGE_NONE : got->count;
    }
}

static manifest_names_t make_names(const manifest_module_t *m,
    const manifest_value_t *v)
{
    const uint32_t count = v->kind == MANIFEST_LIST ? v->count : 0;
    manifest_names_t got = {};

    if (count)
        got.names = manifest_keep(m->made,
            malloc(sizeof(*got.names) * count));
    got.lost = count && !got.names;
    for (uint32_t i = 0; got.names && i < count; i++)
        got.names[got.count++] = v->items[i].text;
    manifest_drop_repeats(&got);
    return (got);
}

bool manifest_take_list(const manifest_module_t *m, const key_rule_t *rule,
    bridge_module_config_t *cfg)
{
    const key_path_t path = { &rule->name, 1 };
    manifest_found_t found = {};
    const manifest_value_t *v = manifest_find_value(m, &path, rule->check,
        &found);
    manifest_names_t got = {};

    if (!v)
        return (false);
    got = make_names(m, v);
    if (got.lost) {
        manifest_tell(m, MANIFEST_TOLD_NO_MEMORY, &path, nullptr);
        return (false);
    }
    put_names(cfg, rule->name, &got, v->kind != MANIFEST_LIST);
    return (true);
}
