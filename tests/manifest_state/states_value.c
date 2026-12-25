/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>
#include <string.h>

#include "states.h"

static char *keep_text(const char *text)
{
    const size_t size = strlen(text) + 1;
    char *copy = malloc(size);

    if (!copy)
        exit(3);
    return (memcpy(copy, text, size));
}

static void draw_list(manifest_value_t *v, uint32_t depth)
{
    const bool same = states_pick(4);
    const enum manifest_value_kind kind = states_pick(2) ? MANIFEST_TEXT
        : (enum manifest_value_kind)(1 + states_pick(5));

    v->items = calloc(3, sizeof(*v->items));
    if (!v->items)
        exit(3);
    v->count = states_pick(4);
    for (uint32_t i = 0; i < v->count; i++)
        do {
            manifest_free_value(&v->items[i]);
            states_draw_value(&v->items[i], depth + 1);
        } while (same && depth < 2 && v->items[i].kind != kind
            && states_pick(200));
}

void states_draw_value(manifest_value_t *v, uint32_t depth)
{
    static const double REALS[] = { 0.5, -1.5, 1, 0, 1e300 };

    *v = (manifest_value_t){ .kind
        = (enum manifest_value_kind)(1 + states_pick(6)) };
    if (v->kind == MANIFEST_LIST && depth > 1)
        v->kind = MANIFEST_TEXT;
    if (v->kind == MANIFEST_TEXT)
        v->text = keep_text(states_text());
    if (v->kind == MANIFEST_WHOLE)
        v->whole = states_whole();
    if (v->kind == MANIFEST_REAL)
        v->real = REALS[states_pick(5)];
    if (v->kind == MANIFEST_FLAG)
        v->flag = states_pick(2);
    if (v->kind == MANIFEST_LIST)
        draw_list(v, depth);
}

void states_draw_fit(manifest_value_t *v, enum manifest_check check)
{
    const manifest_rule_t *rule = states_rule(check);

    states_draw_value(v, 0);
    for (uint32_t i = 0; rule->allow && i < STATES_TRIES
        && !states_allows(v, rule); i++) {
        manifest_free_value(v);
        states_draw_value(v, 0);
    }
}

void states_copy(const manifest_value_t *from, manifest_value_t *to)
{
    *to = *from;
    if (from->text)
        to->text = keep_text(from->text);
    if (!from->items)
        return;
    to->items = calloc(3, sizeof(*to->items));
    if (!to->items)
        exit(3);
    for (uint32_t i = 0; i < from->count; i++)
        states_copy(&from->items[i], &to->items[i]);
}
