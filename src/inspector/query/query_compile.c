/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "query.h"

char query_skip(query_read_t *r)
{
    while (r->text[r->at] == ' ' || r->text[r->at] == '\t')
        r->at++;
    return (r->text[r->at]);
}

inspector_fault_t *query_fault(query_read_t *r, uint32_t at)
{
    r->q->fault.column = at + 1;
    return (&r->q->fault);
}

static bool read_terms(query_read_t *r)
{
    bool failed = query_read_term(r);

    while (!failed && (query_skip(r) == ',' || query_is_join(r))) {
        if (r->text[r->at] == ',') {
            r->at++;
            failed = query_read_term(r);
        } else
            failed = query_join(r);
    }
    return (failed);
}

static int fail_after(query_read_t *r)
{
    inspector_fault_t *f = query_fault(r, r->at);

    snprintf(f->text, sizeof(f->text), "%u: '%c' after a term: write ',' "
        "between 2 terms", f->column, r->text[r->at]);
    return (1);
}

int inspector_compile(const char *text, inspector_query_t *q)
{
    query_read_t r = { text, 0, 0, q };

    q->count = 0;
    q->fault = (inspector_fault_t){};
    if (read_terms(&r))
        return (1);
    if (query_skip(&r))
        return (fail_after(&r));
    return (0);
}
