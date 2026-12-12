/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "bridge.h"

static uint32_t get_list(void *ud, const uint8_t *, uint32_t at,
    const void **items)
{
    const print_t *p = ud;

    return (p->s->get_list(p->s->ud, (bridge_list_ref_t){ p->id, p->type,
        at }, items));
}

static void print_type(const save_source_t *s, uint32_t type)
{
    const save_type_t *t = s->get_type(s->ud, type);
    save_row_t row = {};
    print_t p = { s, 0, type, 0 };

    for (uint32_t r = 0; r < s->count_rows(s->ud, type); r++) {
        row = s->get_row(s->ud, type, r);
        p.id = row.id;
        printf("%s %llu:", show_name(t), (unsigned long long)row.id);
        show_value(t, row.value, get_list, &p);
        printf("%s\n", row.on ? "" : " off");
    }
}

void bridge_save_print(bridge_world_t *w)
{
    char why[SAVE_WHY_MOST] = "";
    save_reads_t r = bridge_save_reads(w);
    save_world_t *s = save_world_open(&r, why);
    save_source_t source = {};

    if (!s) {
        printf("print: %s\n", why);
        return;
    }
    source = save_world_source(s);
    for (uint32_t i = 0; i < source.count_types(source.ud); i++)
        print_type(&source, i);
    save_world_close(s);
}
