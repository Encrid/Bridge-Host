/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "states.h"

void states_due_told(enum manifest_told_kind kind, const char *name,
    const manifest_value_t *v, const char *why)
{
    states_t *g = states_get();

    states_put_told(&g->due, &(manifest_told_t){ kind, &name, 1, v, why });
}

static states_found_t find_own(const states_entry_t *e, const char *name,
    enum manifest_check check)
{
    static manifest_value_t one = { .kind = MANIFEST_WHOLE, .whole = 1 };
    static manifest_value_t raw = { .kind = MANIFEST_TEXT };
    const manifest_rule_t *rule = states_rule(check);
    const char *text = nullptr;
    const uint32_t count = states_count_words(name, &text);
    states_found_t f = { e, e ? &e->own : &raw, nullptr };

    raw.text = (char *)text;
    if (count > 1)
        states_due_told(MANIFEST_TOLD_TWICE, name, nullptr, nullptr);
    if (!count && check == MANIFEST_CHECK_SPLIT)
        f.value = &one;
    else if (count == 1 && !states_allows(f.value, rule))
        states_due_told(MANIFEST_TOLD_WRONG, name, f.value, rule->why);
    if ((count == 1 && !states_allows(f.value, rule)) || count > 1
        || (!count && check != MANIFEST_CHECK_SPLIT))
        f.value = nullptr;
    states_get()->reach[REACH_TWICE] += count > 1;
    states_get()->reach[REACH_SPLIT] += f.value == &one;
    return (f);
}

states_found_t states_due_find(const char *name, enum manifest_check check)
{
    const states_entry_t *e = states_find_entry(name);
    states_found_t f = { e, nullptr, nullptr };

    if (e && e->host == 1)
        f.value = &e->stated;
    if (e && e->host == 1 && e->path[0])
        f.text = e->path;
    if (e && e->host)
        return (f);
    f = find_own(e, name, check);
    states_due_told(f.value ? MANIFEST_TOLD_VALUE : MANIFEST_TOLD_NOT_STATED,
        name, f.value, nullptr);
    return (f);
}
