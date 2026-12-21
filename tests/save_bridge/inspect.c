/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "bridge.h"
#include "bridge_host_inspector.h"
#include "inspect.h"

static void answer(bridge_world_t *w, const char *identity,
    const char *const *requests, uint32_t count)
{
    inspector_source_t s = inspect_get_source(w);
    inspector_config_t c = { &s, 256, 64, 0, 0, 0, 0, identity };
    char why[INSPECTOR_WHY_MOST] = "";
    inspector_t *in = inspector_open(&c, why);
    const char *out = nullptr;
    size_t len = 0;

    if (!in)
        printf("open: %s\n", why);
    for (uint32_t i = 0; in && i < count; i++) {
        len = inspector_answer(in, requests[i], strlen(requests[i]), &out);
        printf("answer: %.*s\n", (int)len, out ? out : "");
    }
    inspector_close(in);
}

int bridge_save_inspect(bridge_save_t *b)
{
    bridge_world_t *w = bridge_save_open(b, b->from);

    if (!w)
        return (1);
    if (bridge_save_fill(w) && (!b->grants || bridge_save_spy(b, w)))
        answer(w, b->grants ? BRIDGE_SAVE_SPY : BRIDGE_SAVE_OWNER, b->losses,
            b->loss_count);
    (void)bridge_destroy(w);
    return (0);
}
