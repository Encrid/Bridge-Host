/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "query.h"

bool query_is_name_char(char c)
{
    return (c && !strchr(" \t,[]!?|~()", c));
}

static bool fail_name(query_read_t *r, uint32_t len)
{
    inspector_fault_t *f = query_fault(r, r->at);

    if (!len)
        snprintf(f->text, sizeof(f->text), "%u: no name of a type",
            f->column);
    else if (len > INSPECTOR_NAME_MOST)
        snprintf(f->text, sizeof(f->text), "%u: a name has %u characters at "
            "most", f->column, INSPECTOR_NAME_MOST);
    else
        snprintf(f->text, sizeof(f->text), "%u: no type '%.*s'", f->column,
            (int)len, r->text + r->at);
    return (true);
}

bool query_read_name(query_read_t *r, bridge_term_t *term)
{
    const inspector_names_t *names = r->q->names;
    const char *name = nullptr;
    uint32_t len = 0;
    uint32_t slot = INSPECTOR_NO_SLOT;

    query_skip(r);
    name = r->text + r->at;
    while (query_is_name_char(name[len]))
        len++;
    if (len && len <= INSPECTOR_NAME_MOST)
        slot = names->find(names->ud, name, len);
    if (slot == INSPECTOR_NO_SLOT)
        return (fail_name(r, len));
    term->slot = slot;
    r->at += len;
    return (false);
}
