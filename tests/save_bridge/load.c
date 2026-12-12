/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "bridge.h"

static void say_result(const save_result_t *r, int refused)
{
    if (refused)
        printf("refused: %s\n", r->why);
    printf("loaded: types %u, entities %u, values %u, losses %u\n", r->types,
        r->entities, r->values, r->losses);
    printf("lost: %s\ncut: %u %s\n", r->lost, r->cuts,
        r->cut);
}

int bridge_save_load(bridge_world_t *w, const save_load_config_t *c,
    const char *identity)
{
    save_reads_t r = bridge_save_reads(w);
    save_writes_t wr = bridge_save_writes(w, identity);
    save_result_t result = {};
    save_world_t *s = save_world_open(&r, result.why);
    save_target_t t = {};
    int refused = 1;

    if (s && save_world_target(s, &wr, &t))
        refused = save_load(&t, c, &result);
    say_result(&result, refused);
    save_world_close(s);
    return (refused);
}
