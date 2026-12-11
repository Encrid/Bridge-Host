/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#ifndef BRIDGE_HOST_NCHANGED_H
    #define BRIDGE_HOST_NCHANGED_H

    #include "bridge_native.h"
    #include "bridge_schema.h"

    #define SEEN_FIELDS { \
        uint32_t n; \
    }

BRIDGE_SCHEMA_STRUCT_TYPE(seen_t, SEEN_FIELDS);
BRIDGE_SCHEMA_STRUCT_DESC(seen_t, SEEN_FIELDS);

#endif
