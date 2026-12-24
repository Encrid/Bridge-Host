/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#include "http.h"

bool inspector_http_is_host(const char *, size_t, const uint8_t *)
{
    return (true);
}

bool http_is_foreign(const char *, size_t)
{
    return (false);
}
