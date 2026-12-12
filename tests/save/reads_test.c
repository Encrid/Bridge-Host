/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "reads.h"

static void show_types(save_world_t *w)
{
    save_source_t source = save_world_source(w);
    const save_source_t *s = &source;
    const bridge_declaration_t *d = nullptr;
    const save_type_t *t = nullptr;
    save_type_t one = {};

    for (uint32_t i = 0; i < s->count_types(s->ud); i++) {
        t = s->get_type(s->ud, i);
        d = t->described[0].at;
        printf("type %s: kind %u, storage %u, size %u, rows %u, set",
            show_name(t), d->kind, d->storage, d->size,
            s->count_rows(s->ud, i));
        for (uint32_t k = 0; k < t->described_count; k++) {
            one = (save_type_t){ &t->described[k], 1, 0 };
            printf(" %s", show_name(&one));
        }
        printf("\n");
    }
}

static int load(save_world_t *w)
{
    static uint8_t bytes[4096];
    mirror_t m = { save_world_source(w) };
    save_target_t t = mirror_get_target(&m);
    save_load_config_t c = { bytes, 0, nullptr, 0, SAVE_KEEP_IDS };
    save_result_t r = {};

    c.len = save_write(&m.source, bytes, sizeof(bytes));
    printf("size: %zu\n", c.len);
    if (save_load(&t, &c, &r))
        printf("refused: %s\n", r.why);
    printf("loaded: types %u, entities %u, values %u\n", r.types,
        r.entities, r.values);
    return (0);
}

int reads_run(int count, char **words)
{
    fake_t f = { count == 3 ? atoi(words[2]) : 0, 0, 0, 0 };
    save_reads_t r = fake_get_reads(&f);
    char why[SAVE_WHY_MOST] = "";
    save_world_t *w = nullptr;

    if (count == 4 && !strcmp(words[1], "writes"))
        return (writes_run(words));
    if (count != 3 || strcmp(words[1], "world"))
        return (2);
    w = save_world_open(&r, why);
    if (!w) {
        printf("open: %s\n", why);
        save_world_close(w);
        return (1);
    }
    show_types(w);
    f.fault = f.fault == FAKE_TEXT_LATE ? FAKE_TEXT : f.fault;
    load(w);
    save_world_close(w);
    return (0);
}
