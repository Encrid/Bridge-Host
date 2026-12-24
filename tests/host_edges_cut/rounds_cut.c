/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#include "host.h"

bool host_has_rounds(uint32_t rounds, uint64_t ran)
{
    return (!rounds || (int64_t)ran < (int32_t)rounds);
}
