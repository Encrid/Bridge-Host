/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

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
    f->found = meet(s->c, f, path, kept);
    s->lk->did++;
}

void content_note_seen(file_t *f, uint32_t at)
{
    f->at = at;
    f->seen = true;
    f->gone = false;
    f->until = 0;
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
    content_note_seen(f, s->at);
}

int read_path(content_t *c, seeing_t *s)
{
    int read = 0;

    for (uint32_t i = 0; i < c->dp->d.files; i++)
        if (c->files[i].at == s->at)
            c->files[i].seen = false;
    read = walk_path(c, s->at, see_file, s);
    if (read >= 0)
        drop_gone(c, s->lk, s->at);
    s->lk->whole++;
    return (read);
}

int look(content_t *c, enum deploy_look kind)
{
    look_t lk = { .did = content_take_left(c) };
    seeing_t s = { c, &lk, 0 };
    bool was_full = c->full;
    int count = 0;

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
    count = content_take_found(c);
    for (int i = 0; i < count; i++)
        load_found(c, c->found[i], kind == DEPLOY_LOOK_FIRST);
    return (content_unload_gone(c, lk.did + reload_held(c)));
}
