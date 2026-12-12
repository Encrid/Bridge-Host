/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "reads.h"

static uint32_t get_list(void *, const uint8_t *value, uint32_t at,
    const void **items)
{
    bridge_items_t h = {};

    memcpy(&h, value + at, sizeof(h));
    *items = value + h.at;
    return (h.count);
}

bool mirror_attach(void *ud, uint64_t id, uint32_t type, save_bytes_t value)
{
    const mirror_t *m = ud;
    const save_type_t *t = m->source.get_type(m->source.ud, type);

    printf("attach %llu %s", (unsigned long long)id, show_name(t));
    printf(value.len ? " (%zu bytes):" : ":", value.len);
    show_value(t, value.at, get_list, ud);
    printf("\n");
    return (true);
}

bool mirror_set_on(void *, uint64_t id, uint32_t type, bool on)
{
    printf("on %llu %u: %s\n", (unsigned long long)id, type,
        on ? "true" : "false");
    return (true);
}
