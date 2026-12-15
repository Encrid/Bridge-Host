/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "chain.h"

int net_join(const net_world_t *w, const void *at, uint64_t len, char *why)
{
    const int calls = (w->seed != nullptr) + (w->load != nullptr)
        + (w->apply != nullptr);
    const char *fault = calls != 3 ? "the world lacks a call of the join"
        : nullptr;

    if (!fault && w->seed(w->ud, at, len))
        fault = "the seed is refused: the world tells why";
    if (!fault && w->load(w->ud))
        fault = "the load of the modules failed";
    if (!fault && w->apply(w->ud, at, len))
        fault = "the apply is refused: the world tells why";
    if (fault)
        snprintf(why, NET_WHY_MOST, "%s", fault);
    return (fault ? NET_REFUSED : 0);
}
