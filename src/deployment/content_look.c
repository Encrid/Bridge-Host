/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

static int order_files(const void *left, const void *right)
{
    const file_t *l = *(file_t *const *)left;
    const file_t *r = *(file_t *const *)right;
    int order = strcmp(l->of->who.identity, r->of->who.identity);

    return (order ? order : strcmp(l->path, r->path));
}

static void read_file(seeing_t *s, file_t *f, const char *path,
    const handed_t *now)
{
    uint64_t mark = hash_bytes(now->bytes, now->len);
    handed_t *kept = nullptr;

    f->unread = false;
    if (!f->path || f->mark != mark)
        kept = host_malloc(sizeof(*kept) + now->len + 1);
    if (!kept)
        return;
    *kept = (handed_t){ .bytes = memcpy(kept + 1, now->bytes, now->len + 1),
        .len = now->len };
    f->mark = mark;
    if (meet(s->c, f, path, kept))
        s->lk->found[s->lk->count++] = f;
    s->lk->did++;
}

void see_file(void *ud, const char *path, os_folder_t *in, const char *name)
{
    seeing_t *s = ud;
    file_t *f = find_file(s->c, path);
    handed_t now = {};

    s->lk->full = s->lk->full || !f;
    if (f)
        now.bytes = os_folder_read_file(in, name, &now.len);
    if (now.bytes) {
        read_file(s, f, path, &now);
    } else if (f) {
        if (!f->unread)
            say("cannot read '%s'\n", path);
        s->lk->did += !f->unread;
        f->unread = keep_path(f, path);
    }
    if (!f)
        return;
    f->at = s->at;
    f->seen = true;
}

int read_path(content_t *c, seeing_t *s)
{
    int read = 0;

    for (uint32_t i = 0; i < c->dp->d.files; i++)
        if (c->files[i].at == s->at)
            c->files[i].seen = false;
    read = walk_path(c, s->at, see_file, s);
    if (read >= 0)
        drop_gone(c, s->lk);
    s->lk->whole++;
    return (read);
}

int look(content_t *c, enum deploy_look kind)
{
    look_t lk = { .found = c->found };
    seeing_t s = { c, &lk, 0 };
    bool was_full = c->full;

    for (s.at = 0; s.at < c->dp->path_count; s.at++)
        if (look_path(c, kind, &s) < 0)
            return (-1);
    retry_unread(c, &s);
    if (lk.full && !c->full)
        say("too many files: %u are looked at\n", c->dp->d.files);
    lk.did += lk.full && !c->full;
    c->full = lk.whole == c->dp->path_count ? lk.full : c->full || lk.full;
    if (was_full && !c->full)
        say("room again: each file is looked at\n");
    lk.did += was_full && !c->full;
    qsort(lk.found, (size_t)lk.count, sizeof(lk.found[0]), order_files);
    for (int i = 0; i < lk.count; i++)
        load_found(c, lk.found[i], kind == DEPLOY_LOOK_FIRST);
    return (lk.did + reload_held(c));
}
