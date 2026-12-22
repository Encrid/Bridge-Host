/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>

#include "bridge_host_net.h"

static void *const volatile CALLS[] = { (void *)net_lockstep_open,
    (void *)net_lockstep_close, (void *)net_lockstep_check,
    (void *)net_lockstep_input, (void *)net_lockstep_step,
    (void *)net_lockstep_pump, (void *)net_lockstep_get_counts,
    (void *)net_lockstep_get_desync };

static int64_t send_none([[maybe_unused]] void *ud,
    [[maybe_unused]] uint32_t peer, [[maybe_unused]] const void *bytes,
    [[maybe_unused]] size_t len)
{
    return (0);
}

static int64_t receive_none([[maybe_unused]] void *ud,
    [[maybe_unused]] uint32_t *peer, [[maybe_unused]] void *room,
    [[maybe_unused]] size_t len)
{
    return (0);
}

static int linked_calls(void)
{
    int linked = 0;

    for (size_t i = 0; i < sizeof(CALLS) / sizeof(CALLS[0]); i++)
        linked += CALLS[i] != nullptr;
    return (linked);
}

int main(int argc, char **argv)
{
    char why[NET_WHY_MOST] = "taken";
    net_transport_t t = { send_none, receive_none, nullptr };
    net_lockstep_config_t c = {};
    net_lockstep_t *l = nullptr;
    uint32_t *at[] = { &c.peers, &c.me, &c.input_bytes, &c.input_delay,
        &c.window, &c.check_every, &c.mtu };

    for (int i = 1; i < argc && i <= 7; i++)
        *at[i - 1] = (uint32_t)strtoul(argv[i], nullptr, 10);
    c.topology = NET_MESH;
    l = net_lockstep_open(&c, &t, why);
    printf("open: %s, %d calls linked\n", l ? "taken" : why,
        linked_calls());
    net_lockstep_close(l);
    return (l == nullptr);
}
