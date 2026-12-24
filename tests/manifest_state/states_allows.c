/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "states.h"

static bool is_word(const char *text, const char *words)
{
    const size_t len = strlen(text);
    size_t end = 0;

    for (const char *at = words; *at; at += end + 1) {
        end = strcspn(at, " ");
        if (len && end == len && !memcmp(at, text, len))
            return (true);
    }
    return (false);
}

static bool is_names(const manifest_value_t *v)
{
    uint32_t names = 0;

    for (uint32_t i = 0; i < v->count; i++)
        names += v->items[i].kind == MANIFEST_TEXT
            && strlen(v->items[i].text) > 0;
    return (v->kind == MANIFEST_LIST && names == v->count);
}

static bool is_pairs(const manifest_value_t *v)
{
    uint32_t pairs = 0;

    for (uint32_t i = 0; i < v->count; i++)
        pairs += v->items[i].count == 2 && is_names(&v->items[i]);
    return (pairs > 0 && pairs == v->count);
}

static bool is_row(const manifest_value_t *v)
{
    uint32_t kinds[MANIFEST_TABLE + 1] = {};

    for (uint32_t i = 0; i < v->count; i++)
        kinds[v->items[i].kind]++;
    return (!v->count || kinds[MANIFEST_TEXT] == v->count
        || kinds[MANIFEST_WHOLE] == v->count
        || kinds[MANIFEST_REAL] == v->count
        || kinds[MANIFEST_FLAG] == v->count);
}

bool states_allows(const manifest_value_t *v, const manifest_rule_t *rule)
{
    const uint32_t a = rule->allow;

    if (v->kind == MANIFEST_FLAG || v->kind == MANIFEST_REAL)
        return (a & (v->kind == MANIFEST_FLAG ? 1U : 4U));
    if (v->kind == MANIFEST_WHOLE)
        return ((a & 2) && rule->least <= v->whole && v->whole <= rule->most);
    if (v->kind == MANIFEST_TEXT)
        return (((a & 8) && is_word(v->text, rule->words))
            || ((a & 16) && (v->text[0] || (a & 32))));
    return (v->kind == MANIFEST_LIST && (((a & 64) && is_names(v))
        || ((a & 128) && is_pairs(v)) || ((a & 256) && is_row(v))));
}
