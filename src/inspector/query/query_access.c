/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "query.h"

static const char *const WORDS[] = { "in", "out", "inout" };
static const enum bridge_access ACCESS[] = {
    BRIDGE_READ, BRIDGE_WRITE, BRIDGE_WRITE
};
constexpr uint32_t WORD_COUNT = sizeof(WORDS) / sizeof(WORDS[0]);

static uint32_t find_access(const char *word, uint32_t len)
{
    uint32_t i = 0;

    while (i < WORD_COUNT && (strlen(WORDS[i]) != len
        || strncmp(WORDS[i], word, len)))
        i++;
    return (i);
}

static bool fail_access(query_read_t *r, uint32_t len, bool closed)
{
    inspector_fault_t *f = query_fault(r, r->at);

    if (!closed)
        snprintf(f->text, sizeof(f->text), "%u: no ']' after the access",
            f->column);
    else
        snprintf(f->text, sizeof(f->text), "%u: the access '%.*s' is not "
            "in, out or inout", f->column, (int)len, r->text + r->at + 1);
    return (true);
}

bool query_read_access(query_read_t *r, bridge_term_t *term)
{
    const char *word = r->text + r->at + 1;
    uint32_t len = 0;
    uint32_t found;

    while (word[len] && word[len] != ']')
        len++;
    if (!word[len])
        return (fail_access(r, len, false));
    found = find_access(word, len);
    if (found == WORD_COUNT)
        return (fail_access(r, len, true));
    term->access = ACCESS[found];
    r->at += len + 2;
    return (false);
}
