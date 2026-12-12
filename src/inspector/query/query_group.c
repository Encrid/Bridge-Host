/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "query.h"

static bool fail_member(query_read_t *r)
{
    inspector_fault_t *f = query_fault(r, r->start);

    snprintf(f->text, sizeof(f->text), "%u: a member of '||' takes no '!', "
        "'?', '~' and no target", f->column);
    return (true);
}

bool query_is_join(const query_read_t *r)
{
    return (r->text[r->at] == '|' && r->text[r->at + 1] == '|');
}

bool query_join(query_read_t *r)
{
    bridge_term_t *last = &r->q->terms[r->q->count - 1];

    if (last->oper != BRIDGE_AND && last->oper != BRIDGE_OR)
        return (fail_member(r));
    last->oper = BRIDGE_OR;
    r->at += 2;
    if (query_read_term(r))
        return (true);
    last = &r->q->terms[r->q->count - 1];
    if (last->oper != BRIDGE_AND)
        return (fail_member(r));
    last->oper = BRIDGE_OR;
    return (false);
}
