/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#ifndef BRIDGE_HOST_AWAITS_H
    #define BRIDGE_HOST_AWAITS_H

    #include "bridge_native.h"
    #include "bridge_schema.h"

    #define MARK_FIELDS { \
        int32_t n; \
    }
    #define PING_FIELDS { \
        int32_t n; \
    }

BRIDGE_SCHEMA_STRUCT_TYPE(mark_t, MARK_FIELDS);
BRIDGE_SCHEMA_STRUCT_DESC(mark_t, MARK_FIELDS);
BRIDGE_SCHEMA_STRUCT_TYPE(ping_t, PING_FIELDS);
BRIDGE_SCHEMA_STRUCT_DESC(ping_t, PING_FIELDS);

constexpr uint32_t AWAITS_SLOTS = 4;
constexpr uint32_t AWAITS_PATH = 1024;

uint32_t *awaits_slots(void);
char *awaits_done(void);
void awaits_add(const bridge_api_t *api, uint32_t wait);

#endif
