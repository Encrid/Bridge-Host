/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef BRIDGE_HOST_INSPECT_H
    #define BRIDGE_HOST_INSPECT_H

    #include "bridge.h"
    #include "bridge_host_inspector.h"

[[nodiscard]] inspector_source_t inspect_get_source(bridge_world_t *w);

int inspect_count_types(void *ud);

int64_t inspect_describe(void *ud, const char *name, uint32_t index,
    bridge_buffer_t out);

int inspect_list_tables(void *ud, bridge_table_row_t *out, int max);

int inspect_table_types(void *ud, uint32_t table, uint32_t *out, int max);

int inspect_read_column(void *ud, uint32_t table, uint32_t type,
    bridge_column_t *out);

int inspect_read_cells(void *ud, uint32_t type, bridge_cell_t *out, int max);

int64_t inspect_read_list(void *ud, bridge_list_ref_t ref,
    const void **items, uint32_t *room);

int inspect_read_messages(void *ud, uint32_t type, void *out, uint32_t len);

int inspect_write(void *ud, const char *identity, const bridge_edit_t *edits,
    uint32_t count);

int inspect_spawn(void *ud, const char *identity, uint64_t *ids,
    uint32_t count);

int inspect_list_systems(void *ud, bridge_system_row_t *out, int max);

int inspect_system_terms(void *ud, uint32_t system, bridge_system_term_t *out,
    int max);

int inspect_system_after(void *ud, uint32_t system, uint32_t *out, int max);

int inspect_match(void *ud, const bridge_match_t *query, uint64_t *out,
    int max);

int inspect_read_value(void *ud, uint64_t id, uint32_t type,
    bridge_buffer_t out);

int inspect_set_system(void *ud, uint32_t system, bool on);

int inspect_system_on(void *ud, uint32_t system);

int64_t inspect_read_tick(void *ud);

int inspect_read_changes(void *ud, uint32_t since, bridge_changed_t *out,
    int max);

#endif
