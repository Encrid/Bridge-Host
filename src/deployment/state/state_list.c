/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

static bool find_names(const stating_t *s, const char *name,
    manifest_names_t *got)
{
    const char *const names[] = { name };
    const module_key_t k = { { s->of->who.identity, s->of->who.backend,
        "all" }, { names, 1 } };
    finding_t f = { .c = s->config, .states = config_states_module,
        .asked = &k };
    const value_t *list = nullptr;

    config_find_first(&f);
    for (uint32_t i = 0; i < f.count; i++) {
        list = f.first[i].value;
        for (uint32_t n = 0; n < list->count; n++)
            manifest_add_name(got, list->items[n].text);
    }
    return (f.count > 0);
}

static void say_names(const stating_t *s, const char *key,
    const manifest_names_t *got)
{
    if (!s->show)
        return;
    say_part("  %s = [", key);
    for (uint32_t i = 0; i < got->count; i++)
        say_part("%s\"%s\"", i ? ", " : "", got->names[i]);
    say("]\n");
}

static value_t *make_list(const stating_t *s, const manifest_names_t *got)
{
    value_t *v = state_keep(s, host_calloc(1, sizeof(*v)));
    value_t *items = state_keep(s, host_calloc(got->count + 1, sizeof(*items)));

    if (!v || !items)
        return (nullptr);
    for (uint32_t i = 0; i < got->count; i++)
        items[i] = (value_t){ .kind = MANIFEST_TEXT,
            .text = (char *)got->names[i] };
    *v = (value_t){ .kind = MANIFEST_LIST, .items = items,
        .count = got->count };
    return (v);
}

int state_find_grant(const stating_t *s, const char *name,
    manifest_found_t *found)
{
    manifest_names_t got = {};
    bool stated = find_names(s, name, &got);
    const value_t *list = nullptr;

    if (stated && !got.lost) {
        say_names(s, name, &got);
        list = make_list(s, &got);
        *found = (manifest_found_t){ list, nullptr };
    }
    free(got.names);
    if (!stated || list)
        return (stated);
    say("%sno memory is left for its %s\n", s->prefix, name);
    return (-1);
}
