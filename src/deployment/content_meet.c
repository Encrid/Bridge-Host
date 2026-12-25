/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

static bool keep_old(const file_t *f, const handed_t *now, const char *why)
{
    const bool other = !why && !content_has_name(f, now->who.identity);

    if (why)
        say("not replaced: %s: %s%s%s\n", f->path, now->who.identity,
            now->who.identity[0] ? " " : "", why);
    else if (other)
        say("not replaced: %s: %s is another module than %s\n", f->path,
            now->who.identity, f->of->who.identity);
    else if (!f->of->who.reloadable)
        say("not replaced: %s: it does not say it can be\n",
            f->of->who.identity);
    return (why || other || !f->of->who.reloadable);
}

static enum replaced check_hot(content_t *c, const file_t *f,
    const handed_t *now)
{
    made_t made = {};
    const char *prefix = state_keep_prefix(&made, "not replaced", f->path,
        now->who.identity);
    const stating_t s = { &c->dp->config, now, prefix, false, &made };
    const value_t *hot = state_find_key(&s, "hot_reload");
    enum replaced got = REPLACE_REFUSED;

    if (hot)
        got = hot->flag ? REPLACED : REPLACE_NOT_HOT;
    state_free(&made);
    return (got);
}

static void replace(content_t *c, file_t *f, handed_t *now, const char *why)
{
    enum replaced got = keep_old(f, now, why) ? REPLACE_KEPT
        : check_hot(c, f, now);

    if (got == REPLACE_REFUSED)
        say("not replaced: %s: %s was refused\n", f->path,
            now->who.identity);
    if (got == REPLACE_NOT_HOT)
        say("not replaced: %s: its hot_reload is false\n",
            now->who.identity);
    c->failed += got == REPLACE_REFUSED;
    if (got != REPLACED) {
        free(now);
        now = nullptr;
    }
    hold_change(c, f, now);
}

bool meet(content_t *c, file_t *f, const char *path, handed_t *now)
{
    const char *why = manifest_read((const unsigned char *)now->bytes,
        now->len, &now->who);
    bool kept = false;

    if (f->path && f->loaded) {
        replace(c, f, now, why);
        return (false);
    }
    kept = keep_path(f, path);
    content_forget(c, f);
    f->left = false;
    free(f->of);
    f->of = now;
    if (why && !now->who.identity[0])
        say("not a module: %s: %s\n", path, why);
    else if (why)
        say("not loaded: %s: %s %s\n", path, now->who.identity, why);
    return (!why && kept);
}
