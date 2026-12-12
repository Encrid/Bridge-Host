/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "query.h"

static void read_oper(query_read_t *r, bridge_term_t *term)
{
    char c = r->text[r->at];

    if (c != '!' && c != '?' && c != '~')
        return;
    term->oper = c == '!' ? BRIDGE_NOT : BRIDGE_OPTIONAL;
    if (c == '~')
        term->oper = BRIDGE_CHANGED;
    r->at++;
}

static bool add_term(query_read_t *r, const bridge_term_t *term,
    uint32_t start)
{
    inspector_query_t *q = r->q;
    inspector_fault_t *f;

    if (q->count < q->most) {
        q->terms[q->count] = *term;
        q->count++;
        return (false);
    }
    f = query_fault(r, start);
    snprintf(f->text, sizeof(f->text), "%u: more than %u terms", f->column,
        q->most);
    return (true);
}

bool query_read_term(query_read_t *r)
{
    bridge_term_t term = { 0, BRIDGE_READ, BRIDGE_AND, 0 };
    uint32_t start = 0;
    inspector_fault_t *f;

    if (query_skip(r) == '[' && query_read_access(r, &term))
        return (true);
    query_skip(r);
    start = r->at;
    r->start = start;
    read_oper(r, &term);
    if (term.oper == BRIDGE_NOT && term.access == BRIDGE_WRITE) {
        f = query_fault(r, start);
        snprintf(f->text, sizeof(f->text), "%u: a term of '!' only reads",
            f->column);
        return (true);
    }
    if (query_read_name(r, &term) || query_read_target(r, &term, start))
        return (true);
    return (add_term(r, &term, start));
}
