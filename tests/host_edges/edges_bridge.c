/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "edges.h"

int host_load(void *, const bridge_artifact_t *)
{
    return (0);
}

int host_reload(void *, const bridge_artifact_t *, uint32_t)
{
    return (0);
}

int host_unload(void *, const char *)
{
    return (0);
}

bool host_ask(void *, const char *, const char *, const char *)
{
    return (true);
}

int walk_path(content_t *, uint32_t, see_fn *, void *)
{
    return (-1);
}
