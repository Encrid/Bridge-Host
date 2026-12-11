/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "reads.h"

static uint32_t find_type(void *ud, const char *name, uint32_t len)
{
    const save_source_t *s = &((mirror_t *)ud)->source;
    const save_type_t *t = nullptr;

    for (uint32_t i = 0; i < s->count_types(s->ud); i++) {
        t = s->get_type(s->ud, i);
        if (strlen(show_name(t)) == len && !memcmp(show_name(t), name, len))
            return (i);
    }
    return (SAVE_NONE);
}

static const save_type_t *get_type(void *ud, uint32_t type)
{
    const save_source_t *s = &((mirror_t *)ud)->source;

    return (s->get_type(s->ud, type));
}

static bool is_free(void *, uint64_t)
{
    return (true);
}

static uint64_t spawn_at(void *, uint64_t id)
{
    return (id);
}

save_target_t mirror_get_target(mirror_t *m)
{
    return ((save_target_t){ find_type, get_type, mirror_relay, is_free,
        spawn_at,
        mirror_attach, mirror_put_text, mirror_set_on, mirror_finish, m });
}
