/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "many.h"

static int find(void *, const char *const *, uint32_t, manifest_found_t *)
{
    return (0);
}

static uint32_t phases(void *, const char ***)
{
    return (0);
}

static uint32_t undeclared(void *, const char *const *, uint32_t)
{
    return (0);
}

static void tell(void *, const manifest_told_t *told)
{
    many_get()->told += told->kind == MANIFEST_TOLD_TWICE;
}

manifest_host_t many_host(void)
{
    return ((manifest_host_t){ nullptr, many_parse, find, phases, undeclared,
        tell });
}
