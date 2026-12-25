/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "stops_rules.h"

static bool is_absent(const char *path)
{
    const int entry = os_path_entry(path);
    size_t len = 0;
    char *text = nullptr;

    if (entry == 3 || strcmp(stops_get()->cut, "absent"))
        return (!entry);
    text = read_whole(path, &len);
    free(text);
    return (!text);
}

bool config_read(config_t *c, const char *name)
{
    const size_t room = strlen(name) + sizeof(".d/local.toml");
    char *own = malloc(room);
    char *local = malloc(room);

    *c = (config_t){ .local = -1 };
    snprintf(own, room, "%s", name);
    snprintf(local, room, "%s.d/local.toml", name);
    if (config_take_file(c, own, -1, 0))
        return (free(local), false);
    if (is_absent(local))
        return (free(local), true);
    c->local = config_add_file(c, local, -1, 0);
    return (c->local >= 0);
}
