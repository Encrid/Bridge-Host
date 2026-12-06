/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "bridge_native.h"

[[gnu::section(MANIFEST_SECTION), gnu::used, gnu::retain]]
static const char WHO[] = MANIFEST;

#ifdef SAID
static constexpr char KNOCK_SAID[] = SAID;
#else
static constexpr char KNOCK_SAID[] = "knock";
#endif

#ifdef WAIT_EACH
[[maybe_unused]] static constexpr bool KNOCK_WAIT_EACH = true;
#else
[[maybe_unused]] static constexpr bool KNOCK_WAIT_EACH = false;
#endif

static bool said;

#ifdef END_AT
static uint32_t rounds;
#endif

#ifdef AGAIN_TIMES
static uint32_t runs;
#endif

#if defined(WAIT) || defined(WAIT_EACH)

static void go_on(void)
{
    char answer[64];

    if (said && !KNOCK_WAIT_EACH)
        return;
    printf("? go on\n");
    fflush(stdout);
    if (!fgets(answer, sizeof(answer), stdin))
        answer[0] = 0;
}

#endif

BRIDGE_NATIVE(say)
{
    bridge_line_t line = { KNOCK_SAID, sizeof(KNOCK_SAID) - 1, 0, 0 };

#ifdef AGAIN_TIMES
    runs++;
    bridge_native_log(api, BRIDGE_LOG_INFO,
        &(bridge_line_t){ "run", 3, runs, 0 });
    return (runs <= AGAIN_TIMES ? BRIDGE_AGAIN : 0);
#endif
#ifdef END_AT
    rounds++;
    if (rounds == END_AT)
        return (BRIDGE_END);
#endif
#if defined(WAIT) || defined(WAIT_EACH)
    go_on();
#endif
    if (!said)
        bridge_native_log(api, BRIDGE_LOG_INFO, &line);
    said = true;
    return (0);
}

BRIDGE_NATIVE(init)
{
    int none = 0;

    BRIDGE_NATIVE_ADD_SYSTEM(api, "say", "update", &none, 0, nullptr, 0,
        nullptr, 0);
    return (0);
}

BRIDGE_NATIVE(shutdown)
{
#ifdef STOP
    printf("shutdown %s\n", STOP);
    fflush(stdout);
#endif
    return (0);
}

BRIDGE_NATIVE(reload)
{
#ifdef SAID_AGAIN
    return (bridge_init(api));
#else
    return (0);
#endif
}
