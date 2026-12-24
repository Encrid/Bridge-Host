/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"
#include "os.h"

bool walk_name(const char *path, see_fn *see, void *ud)
{
    size_t cut = config_folder_size(path);
    char *folder = host_calloc(cut + 1, 1);
    os_folder_t *in = nullptr;
    size_t len = 0;
    bool seen = false;

    if (folder)
        memcpy(folder, path, cut);
    if (folder)
        in = os_folder_open(cut ? folder : ".");
    seen = in && os_folder_read_file(in, path + cut, &len);
    if (seen)
        see(ud, path, in, path + cut);
    os_folder_close(in);
    free(folder);
    return (seen);
}

static void keep_all(content_t *c, uint32_t at)
{
    file_t *f = c->files;

    c->watches[at].shut = true;
    for (uint32_t i = 0; i < c->dp->d.files; i++, f++) {
        if (f->at != at)
            continue;
        content_note_seen(f, at);
    }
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
        keep_all(c, at);
    return (0);
}
