/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef NET_ROOM_H
    #define NET_ROOM_H

    #include "bridge_host_net.h"

[[nodiscard]] bool net_room(char *why, const void *const *held,
    const bool *skip, const char *const *names);

size_t net_times(uint32_t a, uint32_t b);

[[nodiscard]] bool net_fits(uint32_t a, uint32_t b);

[[nodiscard]] uint32_t net_plus(uint32_t a, uint32_t b);

#endif
