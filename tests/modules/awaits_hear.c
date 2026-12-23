/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "awaits.h"

uint32_t *awaits_slots(void)
{
    static uint32_t slots[AWAITS_SLOTS];

    return (slots);
}

char *awaits_done(void)
{
    static char path[AWAITS_PATH];

    return (path);
}

BRIDGE_NATIVE(watch)
{
    return (0);
}

BRIDGE_NATIVE(hear)
{
    uint32_t observer = awaits_slots()[3];
    const bridge_list_t *list = bridge_native_get_list(api, observer);
    const ping_t *ping = nullptr;

    for (uint32_t i = 0; i < list->count; i++) {
        ping = bridge_native_get_message(api, observer, i, sizeof(*ping));
        if (ping->n != 1)
            bridge_native_log(api, BRIDGE_LOG_INFO,
                &(bridge_line_t){ "heard", 5, (uint32_t)ping->n, 0 });
    }
    return (0);
}

void awaits_add(const bridge_api_t *api, uint32_t wait)
{
    uint32_t *slots = awaits_slots();
    bridge_term_t terms[2] = { { slots[0], BRIDGE_READ, BRIDGE_AND, 0 },
        { slots[2], BRIDGE_READ, BRIDGE_NOT, 0 } };

    BRIDGE_NATIVE_ADD_SYSTEM(api, "watch", "update", terms, 2, nullptr, 0,
        &wait, 1);
    terms[0].slot = slots[1];
    slots[3] = BRIDGE_NATIVE_OBSERVER(api, "hear", BRIDGE_ON_MESSAGE, terms,
        1, nullptr, 0, nullptr, 0);
}
