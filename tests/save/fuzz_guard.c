/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "os.h"
#include "world.h"

constexpr size_t GUARD_ROOM = 65536;

static void say_past([[maybe_unused]] int sig)
{
    fputs("fuzz: read past its bytes\n", stdout);
    fflush(stdout);
    _Exit(1);
}

static void guard_signals(fuzz_signal_t *was, bool on)
{
    was[0] = signal(SIGSEGV, on ? say_past : was[0]);
#ifdef SIGBUS
    was[1] = signal(SIGBUS, on ? say_past : was[1]);
#endif
}

int fuzz_load(const save_target_t *t, save_load_config_t *c,
    save_result_t *r, bool past)
{
    uint8_t *room = c->len > GUARD_ROOM ? nullptr : os_reserve(2
        * GUARD_ROOM, GUARD_ROOM);
    uint8_t *at = room ? room + GUARD_ROOM - c->len : nullptr;
    fuzz_signal_t was[2] = { SIG_DFL, SIG_DFL };
    const void *bytes = c->bytes;
    int got = 1;

    if (!room)
        return (got);
    guard_signals(was, true);
    memcpy(at, bytes, c->len);
    c->bytes = at;
    got = save_load(t, c, r);
    if (past)
        printf("fuzz: the byte past %u\n", ((volatile uint8_t *)at)[c->len]);
    guard_signals(was, false);
    c->bytes = bytes;
    os_release(room, 2 * GUARD_ROOM);
    return (got);
}
