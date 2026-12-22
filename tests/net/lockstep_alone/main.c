/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "bridge_host_net.h"

static void *const volatile CALLS[] = { (void *)net_lockstep_open,
    (void *)net_lockstep_close, (void *)net_lockstep_check,
    (void *)net_lockstep_input, (void *)net_lockstep_step,
    (void *)net_lockstep_pump, (void *)net_lockstep_get_counts,
    (void *)net_lockstep_get_desync };

int main(void)
{
    int missing = 0;

    for (size_t i = 0; i < sizeof(CALLS) / sizeof(CALLS[0]); i++)
        missing += CALLS[i] == nullptr;
    return (missing);
}
