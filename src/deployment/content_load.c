/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

static const file_t *get_same(const content_t *c, const char *who)
{
    const file_t *same = nullptr;

    for (uint32_t i = 0; i < c->dp->d.files; i++)
        if (c->files[i].loaded && !strncmp(c->files[i].of->who.identity, who,
            strcspn(who, "@") + 1))
            same = &c->files[i];
    return (same);
}

bool make_artifact(const stating_t *s, const file_t *f, bridge_artifact_t *a)
{
    *a = (bridge_artifact_t){ .backend = s->of->who.backend,
        .bytes = s->of->bytes, .len = s->of->len };
    if (!strcmp(s->of->who.backend, "native"))
        a->path = f->path;
    return (state_found(s, &a->cfg));
}

static bool is_left(const content_t *c, const file_t *f)
{
    const char *who = f->of->who.identity;
    const file_t *same = get_same(c, who);
    const held_t *held = get_held(c->dp, f->of->who.backend);

    if (same)
        say("not loaded: %s: %s is %s\n", f->path, who, same->path);
    else if (!held)
        say("not loaded: %s: %s asks for %s, which the host was not "
            "given\n", f->path, who, f->of->who.backend);
    return (same || !held);
}

static bool is_stated(content_t *c, const file_t *f, bridge_artifact_t *a,
    made_t *made)
{
    const char *prefix = state_keep_prefix(made, "not loaded", f->path,
        f->of->who.identity);
    const stating_t s = { &c->dp->config, f->of, prefix, false, made };
    int load = config_load(c->dp, f->of->who.identity, prefix);

    if (!load)
        say("not loaded: %s: %s, as content.load says\n", f->path,
            f->of->who.identity);
    if (load > 0 && make_artifact(&s, f, a))
        return (true);
    c->failed += load != 0;
    return (false);
}

void load_found(content_t *c, file_t *f, bool first)
{
    bridge_artifact_t a;
    made_t made = {};
    const char *who = f->of->who.identity;
    const held_t *held = get_held(c->dp, f->of->who.backend);
    bool go = !is_left(c, f) && is_stated(c, f, &a, &made);

    if (go)
        go = may_arrive(c, f, held, first);
    if (go && c->bridge.load(c->bridge.ud, &a)) {
        say("not loaded: %s: %s was refused\n", f->path, who);
        go = false;
    }
    if (go) {
        say("loaded: %s, %s, %s\n", who, a.backend, f->path);
        f->loaded = true;
    }
    state_free(&made);
}
