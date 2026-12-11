/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "reads.h"

int64_t mirror_relay(void *, const bridge_relay_t *r)
{
    if (r->out.len < r->len)
        return (-1);
    memcpy(r->out.at, r->bytes, r->len);
    if (r->lost.at)
        ((char *)r->lost.at)[0] = '\0';
    return (0);
}

bool mirror_finish(void *)
{
    return (true);
}
