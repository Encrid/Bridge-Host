/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#ifndef BRIDGE_HOST_STOPS_MODULE_H
    #define BRIDGE_HOST_STOPS_MODULE_H

    #include "bridge_native.h"
    #include "bridge_schema.h"

    #define SHARED_FIELDS { \
        uint32_t n; \
    }

BRIDGE_SCHEMA_STRUCT_TYPE(shared_t, SHARED_FIELDS);
BRIDGE_SCHEMA_STRUCT_DESC(shared_t, SHARED_FIELDS);

int stops_start(const bridge_api_t *api);

    #define NAMED(name) BRIDGE_NATIVE(name)
    #define TEXT_OF(name) #name
    #define TEXT(name) TEXT_OF(name)

#endif
