/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>

#include "manifest_inside.h"

static const char *const SETTINGS[] = { "settings" };

bool manifest_is_setting_list(const manifest_value_t *v)
{
    bool list = v->kind == MANIFEST_LIST;

    for (uint32_t i = 0; list && i < v->count; i++)
        list = v->items[i].kind == v->items[0].kind
            && v->items[i].kind != MANIFEST_LIST
            && v->items[i].kind != MANIFEST_TABLE;
    return (list);
}

static void put_items(const char *name, const manifest_value_t *v,
    bridge_setting_list_t *l)
{
    bridge_value_t *items = (bridge_value_t *)(l + 1);
    bridge_setting_t item = {};

    l->count = v->count;
    l->items = v->count ? items : nullptr;
    for (uint32_t i = 0; i < v->count; i++) {
        item = manifest_get_setting(name, &v->items[i], v->items[i].text);
        l->item = item.kind;
        items[i] = item.v;
    }
}

bool manifest_take_setting_list(const manifest_module_t *m,
    const char *name, const manifest_value_t *v, bridge_setting_t *set)
{
    bridge_setting_list_t *l = manifest_keep(m->made, calloc(1, sizeof(*l)
        + sizeof(bridge_value_t) * v->count));

    set->key = name;
    set->kind = BRIDGE_LIST;
    set->v.l = l;
    if (!l) {
        manifest_tell(m, MANIFEST_TOLD_NO_MEMORY,
            &(key_path_t){ SETTINGS, 1 }, nullptr);
        return (false);
    }
    put_items(name, v, l);
    return (true);
}
