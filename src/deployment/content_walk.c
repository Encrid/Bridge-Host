/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

static os_folder_t *open_sub(const listed_t *at, const char *full, bool kept,
    uint32_t levels)
{
    return (kept && at->is_folder && levels > 1 ? os_folder_open(full)
        : nullptr);
}

static bool walk_folder(const walk_t *w, os_folder_t *in, const char *path,
    uint32_t levels)
{
    listing_t l = {};
    bool walked = list_folder(in, &l);
    bool kept = false;
    char *full = nullptr;
    os_folder_t *sub = nullptr;

    for (uint32_t i = 0; walked && i < l.count; i++) {
        full = join_path(path, l.items[i].name);
        walked = full != nullptr;
        kept = walked && !is_ignored(w->c, full);
        sub = open_sub(&l.items[i], full, kept, levels);
        if (sub)
            walked = walk_folder(w, sub, full, levels - 1);
        if (kept && !l.items[i].is_folder)
            w->see(w->ud, full, in, l.items[i].name);
        os_folder_close(sub);
        free(full);
    }
    free_listing(&l);
    return (walked);
}

int walk_path(content_t *c, uint32_t at, see_fn *see, void *ud)
{
    const walk_t w = { c, see, ud };
    os_folder_t *in = os_folder_open(c->dp->paths[at]);
    bool walked = false;

    if (!in)
        return (walk_file(c, at, see, ud));
    walked = walk_folder(&w, in, c->dp->paths[at], c->dp->d.depth);
    os_folder_close(in);
    if (walked)
        return (1);
    say("cannot look in '%s': no memory is left\n", c->dp->paths[at]);
    return (-1);
}
