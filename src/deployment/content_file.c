/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"
#include "os.h"

static bool offer(const char *path, see_fn *see, void *ud, bool whole)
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
    seen = in && (!whole || os_folder_read_file(in, path + cut, &len));
    if (seen)
        see(ud, path, in, path + cut);
    os_folder_close(in);
    free(folder);
    return (seen);
}

bool walk_name(const char *path, see_fn *see, void *ud)
{
    return (offer(path, see, ud, true));
}

int walk_file(const content_t *c, uint32_t at, see_fn *see, void *ud)
{
    const char *path = c->dp->paths[at];
    const watch_t *w = &c->watches[at];

    if (walk_name(path, see, ud))
        return (0);
    if (!w->read) {
        say("cannot look in '%s'\n", path);
        return (-1);
    }
    if (w->file && os_path_entry(path))
        (void)offer(path, see, ud, false);
    return (0);
}
