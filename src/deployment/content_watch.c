/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

static void start_watch(const content_t *c, uint32_t at)
{
    const char *path = c->dp->paths[at];
    watch_t *w = &c->watches[at];
    int entry = os_path_entry(path);
    char *folder = nullptr;

    os_watch_stop(w->w);
    w->w = nullptr;
    w->file = entry > 0 ? entry < 3 : w->file;
    if (w->file)
        folder = config_get_folder(path);
    if (folder)
        w->w = os_watch_start(folder[0] ? folder : ".", 1);
    else if (!w->file)
        w->w = os_watch_start(path, c->dp->d.depth);
    free(folder);
    w->lost = !w->w && os_path_entry(path) <= 0;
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
    const bool shut = w->shut;
    const bool again = kind == DEPLOY_LOOK_FIRST || w->unread || w->lost
        || taken == 2;
    int read = 0;

    if (again)
        start_watch(c, s->at);
    if (!again && !taken && !w->missing && !shut)
        return (0);
    w->missing = false;
    w->shut = false;
    read = read_path(c, s);
    if (read >= 0 && again && !w->w && !w->lost)
        say("cannot watch '%s': read at each round\n", c->dp->paths[s->at]);
    w->told = w->told && w->shut;
    w->read = w->read || read >= 0;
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
