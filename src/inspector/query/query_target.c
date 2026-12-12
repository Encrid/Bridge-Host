/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "query.h"

static bool fail_target(query_read_t *r, uint32_t at, const char *why)
{
    inspector_fault_t *f = query_fault(r, at);

    snprintf(f->text, sizeof(f->text), "%u: %s", f->column, why);
    return (true);
}

static bool read_field(query_read_t *r, bridge_term_t *term)
{
    const char *text = nullptr;
    uint32_t field = 0;
    uint32_t len = 0;

    if (query_skip(r) != 'u' || r->text[r->at + 1] != 'p')
        return (fail_target(r, r->at, "no 'up' after '('"));
    r->at += 2;
    query_skip(r);
    text = r->text + r->at;
    while (text[len] >= '0' && text[len] <= '9' && field <= UINT16_MAX)
        field = field * 10 + (uint32_t)(text[len++] - '0');
    if (!len || field > UINT16_MAX)
        return (fail_target(r, r->at, "the field of a target is a whole "
            "number below 65536"));
    r->at += len;
    if (query_skip(r) != ')')
        return (fail_target(r, r->at, "no ')' after the field"));
    r->at++;
    term->field = (uint16_t)field;
    return (false);
}

static bool follows_and(const inspector_query_t *q)
{
    uint32_t i = q->count;

    while (i && q->terms[i - 1].oper >= BRIDGE_TARGET_AND)
        i--;
    return (i && q->terms[i - 1].oper == BRIDGE_AND);
}

bool query_read_target(query_read_t *r, bridge_term_t *term, uint32_t start)
{
    if (query_skip(r) != '(')
        return (false);
    if (term->oper != BRIDGE_AND && term->oper != BRIDGE_NOT)
        return (fail_target(r, start, "a target term takes no '?' or '~'"));
    if (term->access == BRIDGE_WRITE)
        return (fail_target(r, start, "a target term only reads"));
    if (!follows_and(r->q))
        return (fail_target(r, start, "a target term follows a term of "
            "and"));
    term->oper = term->oper == BRIDGE_AND ? BRIDGE_TARGET_AND
        : BRIDGE_TARGET_NOT;
    r->at++;
    return (read_field(r, term));
}
