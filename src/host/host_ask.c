/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "host.h"

static bool is_yes(void)
{
    static const char YES[] = "yes";
    size_t at = 0;
    bool same = true;

    for (int c = getchar(); c != EOF && c != '\n'; c = getchar()) {
        same = same && at < sizeof(YES) - 1 && c == YES[at];
        at++;
    }
    return (same && at == sizeof(YES) - 1);
}

bool host_ask([[maybe_unused]] void *ud,
    [[maybe_unused]] const char *identity,
    [[maybe_unused]] const char *backend, [[maybe_unused]] const char *path)
{
    return (is_yes());
}
