/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "replica.h"

uint32_t client_moving(net_client_t *c)
{
    place_t *p = nullptr;
    uint32_t moving = 0;

    for (uint32_t i = 0; c->blend > 0.0 && i < c->s.count; i++) {
        p = &c->places[i];
        if (p->alive && p->world == p->id && p->shown == SHOWN_MOVING) {
            p->dirty = true;
            moving++;
        }
    }
    return (moving);
}
