/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#ifndef TEST_NSAVE_H
    #define TEST_NSAVE_H

    #include "bridge_abi.h"
    #include "bridge_schema.h"

    #ifdef LESS
        #define VEC2_FIELDS { \
            float x; \
        }
    #else
        #define VEC2_FIELDS { \
            float x; \
            float y; \
        }
    #endif
    #define TEAM_VALUES { \
        RED, \
        BLUE = 7 \
    }
    #if defined(RENAMED)
        #define BODY_FIELDS { \
            vec2_t at; \
            int32_t health; \
            team_t team; \
            bridge_text_t label; \
        }
    #elif defined(WIDE)
        #define BODY_FIELDS { \
            vec2_t at; \
            int64_t hp; \
            team_t team; \
            bridge_text_t label; \
        }
    #else
        #define BODY_FIELDS { \
            vec2_t at; \
            int32_t hp; \
            team_t team; \
            bridge_text_t label; \
        }
    #endif

BRIDGE_SCHEMA_STRUCT_TYPE(vec2_t, VEC2_FIELDS);
BRIDGE_SCHEMA_STRUCT_DESC(vec2_t, VEC2_FIELDS);
    #ifdef WIDE_TEAM
BRIDGE_SCHEMA_ENUM_TYPE(team_t, uint16_t, TEAM_VALUES);
BRIDGE_SCHEMA_ENUM_DESC(team_t, uint16_t, TEAM_VALUES);
    #else
BRIDGE_SCHEMA_ENUM_TYPE(team_t, uint8_t, TEAM_VALUES);
BRIDGE_SCHEMA_ENUM_DESC(team_t, uint8_t, TEAM_VALUES);
    #endif
BRIDGE_SCHEMA_STRUCT_TYPE(body_t, BODY_FIELDS);
    #if defined(RENAMED) && !defined(BARE)
BRIDGE_SCHEMA_STRUCT_DESC_WAS(body_t, { health hp; }, BODY_FIELDS);
    #else
BRIDGE_SCHEMA_STRUCT_DESC(body_t, BODY_FIELDS);
    #endif
BRIDGE_SCHEMA_STRUCT_TYPE(lit_t, { uint8_t level; });
BRIDGE_SCHEMA_STRUCT_DESC(lit_t, { uint8_t level; });

#endif
