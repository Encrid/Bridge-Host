/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

static void start_watch(const content_t *c, uint32_t at, watch_t *w)
{
    const char *path = c->dp->paths[at];
    int entry = os_path_entry(path);
    char *folder = nullptr;

    *w = (watch_t){ .file = entry ? entry > 0 && entry < 3 : w->file,
        .read = w->read };
    if (!w->file) {
        w->w = os_watch_start(path, c->dp->d.depth);
        return;
    }
    folder = config_get_folder(path);
    if (folder)
        w->w = os_watch_start(folder[0] ? folder : ".", 1);
    free(folder);
}

static int take_names(content_t *c, seeing_t *s)
{
    const watch_t *w = &c->watches[s->at];
    const char *path = c->dp->paths[s->at];
    const char *leaf = path + config_folder_size(path);
    const char *name = nullptr;
    char *full = nullptr;
    int whole = 0;
    int got = os_watch_take(w->w, &name);

    for (; got == 1; got = os_watch_take(w->w, &name)) {
        full = w->file ? nullptr : join_path(path, name);
        if (w->file)
            whole |= !strcmp(name, leaf);
        else if (!full || (!is_ignored(c, full)
            && !walk_name(full, see_file, s)))
            whole = 1;
        free(full);
    }
    return (got ? 2 : whole);
}

int look_path(content_t *c, enum deploy_look kind, seeing_t *s)
{
    watch_t *w = &c->watches[s->at];
    int taken = kind == DEPLOY_LOOK_NOTICES && w->w ? take_names(c, s) : 1;
    int read = 0;

    taken = w->unread ? 2 : taken;
    if (kind == DEPLOY_LOOK_FIRST || taken == 2) {
        os_watch_stop(w->w);
        start_watch(c, s->at, w);
    }
    taken = taken ? taken : w->missing;
    w->missing = false;
    if (taken)
        read = read_path(c, s);
    w->read |= taken && read >= 0;
    if (read >= 0 && !w->w && (kind == DEPLOY_LOOK_FIRST || taken == 2))
        say("cannot watch '%s': read at each round\n", c->dp->paths[s->at]);
    w->unread = content_is_unread(read);
    return (read);
}

void retry_unread(content_t *c, seeing_t *s)
{
    for (uint32_t i = 0; i < c->dp->d.files; i++) {
        s->at = c->files[i].at;
        if (c->files[i].unread)
            (void)walk_name(c->files[i].path, see_file, s);
    }
}

void stop_watches(content_t *c)
{
    for (uint32_t i = 0; c->watches && i < c->dp->path_count; i++)
        os_watch_stop(c->watches[i].w);
    free(c->watches);
}
