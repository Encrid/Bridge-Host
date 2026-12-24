/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "ends.h"

void ends_check_idle(deploy_content_t *c)
{
    ends_t *g = ends_get();
    uint32_t idle = 0;

    if (g->away[0] || g->away[1] || g->away[2])
        return;
    for (uint32_t i = 0; i < ENDS_IDLE; i++) {
        g->reads = 0;
        if (deploy_content_look(c, DEPLOY_LOOK_NOTICES))
            ends_fail("a content at rest has work");
        idle = g->reads ? 0 : idle + 1;
        if (idle == 2)
            return;
    }
    ends_fail("a content at rest reads its files for ever");
}
