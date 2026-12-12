/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#ifndef SAVE_BRIDGE_FILL_H
    #define SAVE_BRIDGE_FILL_H

    #include "bridge.h"
    #include "nsave.h"

typedef struct {
    body_t body;
    alignas(8) char label[8];
} fill_body_t;

typedef struct {
    bag_t bag;
    alignas(8) spot_t spots[3];
    alignas(8) uint16_t counts[1];
} fill_bag_t;

#endif
