/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "bridge.h"

static const char *const TYPES[] = { "save:vec2_t", "save:team_t",
    "save:body_t", "save:body", "save:lit_t", "save:spot_t", "save:bag_t" };

void bridge_save_mode(bridge_save_t *b, const char *mode)
{
    const char *spy = strstr(mode, "spy");

    b->grants = spy ? (uint8_t)(1 + !strcmp(spy, "spyall")) : 0;
    b->track = !strncmp(mode, "inspect", 7);
}

bool bridge_save_spy(const bridge_save_t *b, bridge_world_t *w)
{
    bridge_artifact_t a = bridge_save_artifact(b->into, BRIDGE_SAVE_SPY);

    a.cfg.read = TYPES;
    a.cfg.read_count = sizeof(TYPES) / sizeof(TYPES[0]);
    if (b->grants > 1) {
        a.cfg.write = TYPES;
        a.cfg.write_count = a.cfg.read_count;
    }
    if (!bridge_load(w, &a))
        return (true);
    printf("bridge_load refused the spy\n");
    return (false);
}
