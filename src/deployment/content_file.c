/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"
#include "os.h"

bool walk_name(const char *path, see_fn *see, void *ud)
{
    const char *name = nullptr;
    os_folder_t *in = open_folder_of(path, &name);
    size_t len = 0;
    bool seen = in && os_folder_read_file(in, name, &len);

    if (seen)
        see(ud, path, in, name);
    os_folder_close(in);
    return (seen);
}

static bool is_below(const file_t *f, uint32_t at, const char *folder)
{
    const size_t len = folder ? strlen(folder) : 0;

    if (!f->path || f->at != at)
        return (false);
    return (!len || (!strncmp(f->path, folder, len) && f->path[len] == '/'));
}

void content_keep(content_t *c, uint32_t at, const char *folder)
{
    watch_t *w = &c->watches[at];
    file_t *f = c->files;
    uint32_t kept = 0;

    for (uint32_t i = 0; i < c->dp->d.files; i++, f++) {
        if (!is_below(f, at, folder))
            continue;
        kept++;
        w->told |= f->unread;
        if (!f->gone)
            content_note_seen(f, at);
    }
    if (folder && !kept)
        return;
    if (!w->told)
        say("cannot read '%s'\n", folder ? folder : c->dp->paths[at]);
    w->told = true;
    w->shut = true;
}

int walk_file(content_t *c, uint32_t at, see_fn *see, void *ud)
{
    const char *path = c->dp->paths[at];

    if (walk_name(path, see, ud))
        return (0);
    if (!c->watches[at].read) {
        say("cannot look in '%s'\n", path);
        return (-1);
    }
    if (os_path_entry(path))
        content_keep(c, at, nullptr);
    return (0);
}
