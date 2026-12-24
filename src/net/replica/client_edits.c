/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "replica.h"
#include "room.h"

bool client_check_edits(const net_client_t *c, char *why)
{
    if (net_fits(c->s.count, c->s.types))
        return (true);
    return (replica_say(why, "the states of %u entities with %u types are "
        "more than %u edits", c->s.count, c->s.types, UINT32_MAX));
}
