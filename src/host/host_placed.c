/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "host.h"

uintptr_t host_find_module(const host_t *h, const char *identity)
{
    const size_t len = strcspn(identity, "@") + 1;
    const int room = bridge_list_modules(h->w, nullptr, 0);
    bridge_module_info_t *all = room < 0 ? nullptr
        : host_calloc((size_t)room + 1, sizeof(*all));
    const int count = all ? bridge_list_modules(h->w, all, room) : 0;
    uintptr_t at = all ? 0 : HOST_UNKNOWN;

    for (int i = 0; i < count; i++)
        if (!strncmp(all[i].identity, identity, len))
            at = (uintptr_t)all[i].identity;
    free(all);
    return (at);
}

bool host_is_placed(const host_t *h, const char *identity, uintptr_t was)
{
    const uintptr_t is = host_find_module(h, identity);

    return (is && is != was && is != HOST_UNKNOWN && was != HOST_UNKNOWN);
}
