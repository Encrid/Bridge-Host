/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "edges.h"

static bool is_cut(const char *name)
{
    return (!strcmp(edges_get()->cut, name));
}

int content_take_left(content_t *c)
{
    int left = 0;

    for (uint32_t i = 0; i < c->dp->d.files; i++) {
        c->files[i].found = c->files[i].found && !is_cut("left");
        left += c->files[i].found;
    }
    return (left);
}

enum deploy_look content_start_look(const content_t *c, enum deploy_look kind)
{
    return (c->unstarted && !is_cut("start") ? DEPLOY_LOOK_FIRST : kind);
}

bool content_is_unread(int read)
{
    return (read < 0 && !is_cut("unread"));
}

bool content_is_gone(const file_t *f, uint32_t at)
{
    return (f->path && !f->seen && !is_cut("stay")
        && (f->at == at || is_cut("gone")));
}
