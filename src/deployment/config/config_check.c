/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "config.h"
#include "say.h"

#if defined(BH_TEST_CUT_UNKNOWN) && !defined(BH_TEST_BUILD)
    #error BH_TEST_CUT_UNKNOWN is for the test build of Bridge-Host only
#endif
#ifdef BH_TEST_CUT_UNKNOWN
constexpr bool CUT_UNKNOWN = true;
#else
constexpr bool CUT_UNKNOWN = false;
#endif

static const char *check_order(const entry_t *e)
{
    if (e->depth == 2 && !strcmp(e->key[1], "before"))
        return (config_check_value(&e->value, CHECK_PAIRS));
    if (e->depth == 2 && !strcmp(e->key[1], "unload_before"))
        return (config_check_unloads(&e->value));
    return ("no key of Bridge-Host's or Bridge's");
}

static const char *check_entry(const config_t *c, const entry_t *e,
    bool local)
{
    const char *top = e->key[0];

    if (!strcmp(top, "module"))
        return (config_check_module(c, e));
    if (!strcmp(top, "content"))
        return (config_check_content(e));
    if (!strcmp(top, "order"))
        return (check_order(e));
    if (!strcmp(top, "backend"))
        return (config_check_backend(e, local));
    if (!strcmp(top, "ranges"))
        return (config_check_ranges(e, local));
    return (CUT_UNKNOWN ? nullptr : config_check_world(e, local));
}

static const char *check_header(const cfile_t *f, const entry_t *table)
{
    const entry_t *e = nullptr;

    for (uint32_t i = 0; i < f->toml.count; i++) {
        e = &f->toml.entries[i];
        if (e->value.kind && e->depth > table->depth && toml_has_prefix(e,
            (const char *const *)table->key, table->depth))
            return (nullptr);
    }
    return ("a table with nothing in it");
}

static uint32_t check_file(const config_t *c, uint32_t at)
{
    const cfile_t *f = &c->files[at];
    const entry_t *e = nullptr;
    const char *why = nullptr;
    uint32_t refused = 0;

    for (uint32_t i = 0; i < f->toml.count; i++) {
        e = &f->toml.entries[i];
        why = e->value.kind ? check_entry(c, e, (int32_t)at == c->local)
            : check_header(f, e);
        if (why) {
            say_part("refused: %s:%u: ", f->path, e->line);
            config_say_key((const char *const *)e->key, e->depth);
            say(": %s\n", why);
        }
        refused += why != nullptr;
    }
    return (refused);
}

uint32_t config_check(config_t *c)
{
    uint32_t refused = 0;

    for (uint32_t i = 0; i < c->count; i++)
        refused += check_file(c, i);
    c->refused += refused;
    return (refused);
}
