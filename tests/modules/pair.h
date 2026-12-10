/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#ifndef BRIDGE_HOST_PAIR_H
    #define BRIDGE_HOST_PAIR_H

    #include "bridge_module.h"

    #if WIDE
        #define SHARED_FIELDS { \
            uint32_t a; \
            uint32_t b; \
        }
    #else
        #define SHARED_FIELDS { \
            uint32_t a; \
        }
    #endif

BRIDGE_SCHEMA_STRUCT_TYPE(shared_t, SHARED_FIELDS);
BRIDGE_SCHEMA_STRUCT_DESC(shared_t, SHARED_FIELDS);

#endif
