/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>

#include "reads.h"

static void load(writer_t *wr, save_world_t *w, save_target_t *t,
    const char *why)
{
    static uint8_t bytes[4096];
    save_load_config_t c = { bytes, 0, nullptr, 0, SAVE_NEW_IDS };
    save_result_t r = {};

    wr->mirror.source = save_world_source(w);
    c.len = save_write(&wr->mirror.source, bytes, sizeof(bytes));
    c.ids = wr->fault & WRITE_KEEP ? SAVE_KEEP_IDS : SAVE_NEW_IDS;
    printf("find game:None: %u\n", t->find_type(t->ud, "game:None", 9));
    if (save_load(t, &c, &r))
        printf("refused: %s\nworld: %s\n", r.why, why);
    printf("loaded: types %u, entities %u, values %u\n", r.types,
        r.entities, r.values);
}

int writes_run(char **words)
{
    writer_t wr = { .fault = atoi(words[2]) };
    fake_t f = { wr.fault & WRITE_OFF ? 0 : FAKE_ALL_ON, 0, 0, 0 };
    save_reads_t r = fake_get_reads(&f);
    save_writes_t ws = writer_get_writes(&wr, (uint32_t)atoi(words[3]));
    char why[SAVE_WHY_MOST] = "";
    save_world_t *w = save_world_open(&r, why);
    save_target_t t = {};

    if (!w) {
        printf("open: %s\n", why);
        return (1);
    }
    if (!save_world_target(w, &ws, &t) || !save_world_target(w, &ws, &t)) {
        printf("target: %s\n", why);
        save_world_close(w);
        return (1);
    }
    load(&wr, w, &t, why);
    save_world_close(w);
    return (0);
}
