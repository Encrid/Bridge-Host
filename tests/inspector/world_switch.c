/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "world_fake.h"

int fake_set_system(void *ud, uint32_t system, bool on)
{
    printf("switch: system %u, on %d\n", system, (int)on);
    return (*(int *)ud == FAKE_SWITCH);
}

int fake_system_on(void *ud, uint32_t system)
{
    int fault = *(int *)ud;

    if (fault == FAKE_SYSTEM_ON)
        return (-1);
    return (fault == FAKE_SYSTEM_ON_TWO ? 2 : system != 2);
}
