/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "deploy_test.h"

static int fake_load([[maybe_unused]] void *ud, const bridge_artifact_t *a)
{
    printf("bridge load %s\n", a->cfg.identity);
    return (0);
}

static int fake_reload([[maybe_unused]] void *ud,
    const bridge_artifact_t *artifacts, uint32_t count)
{
    for (uint32_t i = 0; i < count; i++)
        printf("bridge reload %s\n", artifacts[i].cfg.identity);
    return (0);
}

static int fake_unload([[maybe_unused]] void *ud, const char *identity)
{
    printf("bridge unload %s\n", identity);
    return (0);
}

static bool fake_ask(void *ud, const char *identity,
    [[maybe_unused]] const char *backend, [[maybe_unused]] const char *path)
{
    printf("asked %s\n", identity);
    return (!strcmp(ud, "yes"));
}

deploy_bridge_t make_fake_bridge(const char *answer)
{
    bool asks = strcmp(answer, "none") != 0;

    return ((deploy_bridge_t){ fake_load, fake_reload, fake_unload,
        nullptr, asks ? fake_ask : nullptr, (void *)answer });
}
