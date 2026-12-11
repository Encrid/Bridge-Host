/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "reads.h"

static uint32_t get_text(void *ud, const void *cell, const char **text)
{
    bridge_text_t at = {};

    memcpy(&at, cell, sizeof(at));
    *text = ((mirror_t *)ud)->arena + at.at;
    return (at.len);
}

bool mirror_attach(void *ud, uint64_t id, uint32_t type, const void *value)
{
    const mirror_t *m = ud;
    const save_type_t *t = m->source.get_type(m->source.ud, type);

    printf("attach %llu %s:", (unsigned long long)id, show_name(t));
    show_value(t, value, get_text, ud);
    printf("\n");
    return (true);
}

bool mirror_put_text(void *ud, void *cell, const char *text, uint32_t len)
{
    mirror_t *m = ud;
    bridge_text_t at = { m->used, len };

    memcpy(m->arena + m->used, text, len);
    m->used += len;
    memcpy(cell, &at, sizeof(at));
    return (true);
}

bool mirror_set_on(void *, uint64_t id, uint32_t type, bool on)
{
    printf("on %llu %u: %s\n", (unsigned long long)id, type,
        on ? "true" : "false");
    return (true);
}
