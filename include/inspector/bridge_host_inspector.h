/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef BRIDGE_HOST_INSPECTOR_H
    #define BRIDGE_HOST_INSPECTOR_H

    #include <stddef.h>
    #include <stdint.h>

    #include "bridge_abi.h"

constexpr uint32_t INSPECTOR_NO_SLOT = UINT32_MAX;
constexpr uint32_t INSPECTOR_NAME_MOST = 127;
constexpr uint32_t INSPECTOR_FAULT_MOST = 192;

typedef struct {
    uint32_t (*find)(void *ud, const char *name, uint32_t len);
    void *ud;
} inspector_names_t;

typedef struct {
    uint32_t column;
    char text[INSPECTOR_FAULT_MOST];
} inspector_fault_t;

typedef struct {
    const inspector_names_t *names;
    bridge_term_t *terms;
    uint32_t most;
    uint32_t count;
    inspector_fault_t fault;
} inspector_query_t;

[[nodiscard]] int inspector_compile(const char *text, inspector_query_t *q);

#endif
