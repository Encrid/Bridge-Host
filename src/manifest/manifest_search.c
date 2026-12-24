/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "manifest_inside.h"

uint32_t manifest_search(const manifest_module_t *m, const char *key,
    const char **value)
{
    return (manifest_count(m->who->identity, m->who->size, key, value));
}
