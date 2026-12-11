/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "save.h"

static uint32_t find_field(const save_type_t *w, const save_field_in_t *f)
{
    for (uint32_t i = 0; i < w->field_count; i++)
        if (strlen(w->fields[i].path) == f->path_len
            && !memcmp(w->fields[i].path, f->path, f->path_len))
            return (i);
    return (SAVE_NONE);
}

static int take_loss(save_load_t *l, const save_type_in_t *t,
    const save_field_in_t *f)
{
    char name[2 * SAVE_NAME_MOST + 2];
    uint32_t k = 0;

    snprintf(name, sizeof(name), "%.*s", (int)t->name_len, t->name);
    if (f)
        snprintf(name + t->name_len, sizeof(name) - t->name_len, ".%.*s",
            (int)f->path_len, f->path);
    while (k < l->c->loss_count && strcmp(l->c->losses[k], name))
        k++;
    if (k == l->c->loss_count)
        return (save_fail(l, "a loss that the list lacks: %s", name));
    l->used[k] = true;
    l->r->losses++;
    return (0);
}

static int match_field(save_load_t *l, const save_type_in_t *t,
    const save_type_t *w, save_field_in_t *f)
{
    uint32_t at = find_field(w, f);
    const save_field_t *wf = nullptr;
    const char *type = nullptr;

    if (at == SAVE_NONE)
        return (take_loss(l, t, f));
    wf = &w->fields[at];
    type = wf->type ? wf->type : "";
    if (wf->kind != f->kind || strlen(type) != f->type_len
        || memcmp(type, f->type, f->type_len))
        return (save_fail(l, "%.*s.%.*s: kind %u of '%.*s' in the save, kind "
            "%u of '%s' in the world", (int)t->name_len, t->name,
            (int)f->path_len, f->path, f->kind, (int)f->type_len, f->type,
            wf->kind, type));
    if (save_check_width(l, t, wf, f))
        return (1);
    f->world = at;
    if (wf->count < f->count)
        return (take_loss(l, t, f));
    return (0);
}

static int match_type(save_load_t *l, save_type_in_t *t)
{
    uint32_t at = l->t->find_type(l->t->ud, t->name, t->name_len);
    const save_type_t *w;
    int failed = 0;

    if (at == SAVE_NONE)
        return (take_loss(l, t, nullptr));
    w = l->t->get_type(l->t->ud, at);
    if (w->kind != t->kind)
        return (save_fail(l, "%.*s: kind %u in the save, kind %u in the "
            "world", (int)t->name_len, t->name, t->kind, w->kind));
    t->world = at;
    if (w->size > l->value_most)
        l->value_most = w->size;
    for (uint32_t i = 0; i < t->field_count && !failed; i++)
        failed = match_field(l, t, w, &l->fields[t->first + i]);
    return (failed);
}

int save_match(save_load_t *l)
{
    int failed = 0;

    for (uint32_t i = 0; i < l->type_count && !failed; i++)
        failed = match_type(l, &l->types[i]);
    for (uint32_t k = 0; k < l->c->loss_count && !failed; k++)
        if (!l->used[k])
            failed = save_fail(l, "the list names %s, which the load does "
                "not lose", l->c->losses[k]);
    return (failed);
}
