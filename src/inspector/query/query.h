/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef QUERY_H
    #define QUERY_H

    #include "bridge_host_inspector.h"

typedef struct {
    const char *text;
    uint32_t at;
    uint32_t start;
    inspector_query_t *q;
} query_read_t;

char query_skip(query_read_t *r);

bool query_is_name_char(char c);

bool query_read_term(query_read_t *r);

bool query_read_access(query_read_t *r, bridge_term_t *term);

bool query_read_name(query_read_t *r, bridge_term_t *term);

inspector_fault_t *query_fault(query_read_t *r, uint32_t at);

bool query_read_target(query_read_t *r, bridge_term_t *term, uint32_t start);

bool query_is_join(const query_read_t *r);

bool query_join(query_read_t *r);

#endif
