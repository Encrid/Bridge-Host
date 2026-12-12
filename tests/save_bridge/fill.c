/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "bridge.h"
#include "nsave.h"

static bool put_body(const save_target_t *t, uint64_t id, float x,
    const char *label)
{
    uint32_t type = t->find_type(t->ud, "save:body_t", 11);
    body_t body = { { x, x * 2 }, (int32_t)x * -3, BLUE, {} };

    return (t->put_text(t->ud, &body.label, label, (uint32_t)strlen(label))
        && t->attach(t->ud, id, type, &body));
}

static bool put_lit(const save_target_t *t, uint64_t id, uint8_t level,
    bool on)
{
    uint32_t type = t->find_type(t->ud, "save:lit_t", 10);
    lit_t lit = { level };

    return (t->attach(t->ud, id, type, &lit) && t->set_on(t->ud, id, type,
        on));
}

static bool fill_target(const save_target_t *t)
{
    uint32_t mark = t->find_type(t->ud, "save:body", 9);
    uint64_t ids[2] = { BRIDGE_SAVE_FIRST, BRIDGE_SAVE_FIRST + 1 };

    return (t->spawn(t->ud, ids, 2, true) == 2
        && put_body(t, ids[0], 1.5f, "hero")
        && put_body(t, ids[1], 4, "") && t->attach(t->ud, ids[1], mark, "")
        && put_lit(t, ids[0], 1, true) && put_lit(t, ids[1], 2, false)
        && t->finish(t->ud));
}

bool bridge_save_fill(bridge_world_t *w)
{
    char why[SAVE_WHY_MOST] = "";
    save_reads_t r = bridge_save_reads(w);
    save_writes_t wr = bridge_save_writes(w, BRIDGE_SAVE_OWNER);
    save_world_t *s = save_world_open(&r, why);
    save_target_t t = {};
    bool good = s && save_world_target(s, &wr, &t) && fill_target(&t);

    if (!good)
        printf("fill: %s\n", why);
    save_world_close(s);
    return (good);
}
