/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

void hold_change(content_t *c, file_t *f, handed_t *now)
{
    free(f->next);
    f->next = now;
    c->changed_at = os_get_now();
    if (now && c->dp->d.settle)
        say("held: %s: %s, for content.settle\n", f->path,
            now->who.identity);
}

static file_t **gather(const content_t *c, uint32_t *held)
{
    uint64_t wait = (uint64_t)c->dp->d.settle * 1000000u;

    *held = 0;
    for (uint32_t i = 0; i < c->dp->d.files; i++)
        if (c->files[i].next)
            c->found[(*held)++] = &c->files[i];
    if (!*held || os_get_now() - c->changed_at < wait)
        return (nullptr);
    return (c->found);
}

static bool state_held(content_t *c, file_t **list, bridge_artifact_t *a,
    made_t *made)
{
    const char *prefix = state_keep_prefix(made, "not replaced",
        (*list)->path, (*list)->next->who.identity);
    const stating_t s = { &c->dp->config, (*list)->next, prefix, false,
        made };

    return (make_artifact(&s, *list, a));
}

static void end_held(content_t *c, file_t *f, bool replaced)
{
    if (replaced) {
        say("replaced: %s by %s, %s\n", f->of->who.identity,
            f->next->who.identity, f->path);
        free(f->of);
        f->of = f->next;
    } else {
        say("not replaced: %s: %s was refused\n", f->path,
            f->next->who.identity);
        free(f->next);
        c->failed++;
    }
    f->next = nullptr;
}

int reload_held(content_t *c)
{
    uint32_t held = 0;
    file_t **list = gather(c, &held);
    bridge_artifact_t *a = list ? host_calloc(held, sizeof(*a)) : nullptr;
    made_t *made = a ? host_calloc(held, sizeof(*made)) : nullptr;
    bool go = made != nullptr;
    int waiting = list ? 0 : (int)held;

    for (uint32_t i = 0; made && i < held; i++)
        if (!state_held(c, &list[i], &a[i], &made[i]))
            go = false;
    go = go && !c->bridge.reload(c->bridge.ud, a, held);
    c->worked += go;
    for (uint32_t i = 0; list && i < held; i++) {
        if (made)
            state_free(&made[i]);
        end_held(c, list[i], go);
    }
    free(made);
    free(a);
    return (waiting);
}
