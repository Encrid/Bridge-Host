/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

static int take_names(content_t *c, seeing_t *s)
{
    const char *name = nullptr;
    char *full = nullptr;
    int whole = 0;
    int got = os_watch_take(c->watches[s->at], &name);

    for (; got == 1; got = os_watch_take(c->watches[s->at], &name)) {
        full = join_path(c->dp->paths[s->at], name);
        if (!full || (!is_ignored(c, full) && !walk_name(full, see_file, s)))
            whole = 1;
        free(full);
    }
    return (got ? 2 : whole);
}

int look_path(content_t *c, enum deploy_look kind, seeing_t *s)
{
    os_watch_t **w = &c->watches[s->at];
    int taken = kind == DEPLOY_LOOK_NOTICES && *w ? take_names(c, s) : 1;
    int read = 0;

    if (kind == DEPLOY_LOOK_FIRST || taken == 2) {
        os_watch_stop(*w);
        *w = os_watch_start(c->dp->paths[s->at], c->dp->d.depth);
    }
    if (taken)
        read = read_path(c, s);
    if (read == 1 && !*w && (kind == DEPLOY_LOOK_FIRST || taken == 2))
        say("cannot watch '%s': read at each round\n", c->dp->paths[s->at]);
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
        os_watch_stop(c->watches[i]);
    free(c->watches);
}
