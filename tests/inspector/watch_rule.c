/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "watch_rule.h"


static const char ASK[] = "{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":"
    "\"world.watch\",\"params\":{\"since\":%u,\"from\":%u,\"most\":%u,"
    "\"tick\":%lld}}";

static int64_t ask_page(watch_world_t *w, const watch_ask_t *a,
    int64_t *tick)
{
    char got[RPC_TEXT_MOST];
    const char *out = nullptr;
    const char *p = nullptr;
    size_t n = 0;

    snprintf(got, sizeof(got), ASK, a->since, a->from, a->most,
        (long long)a->tick);
    n = inspector_answer(w->in, got, strlen(got), &out);
    snprintf(got, sizeof(got), "%.*s", (int)n, out);
    p = strstr(got, "\"result\":{\"tick\":");
    if (!p) {
        printf("seed %llu: %s\n", (unsigned long long)w->seed, got);
        return (-1);
    }
    *tick = strtoll(p + 17, nullptr, 10);
    for (p = strstr(got, "{\"table\":"); p; p = strstr(p + 1, "{\"table\":"))
        w->pending[(strtoul(p + 9, nullptr, 10) - 1) % WATCH_TABLES_MOST] =
            false;
    p = strstr(got, "\"next\":") + 7;
    return (strncmp(p, "null", 4) ? strtoll(p, nullptr, 10) : 0);
}

static int64_t watch_pass(watch_world_t *w, uint32_t since, bool again,
    bool quiet)
{
    watch_ask_t a = { since, 0, 0, 0, 0 };
    int64_t tick = 0;
    int64_t next = 0;

    do {
        a.most = 1 + watch_random(w, w->page);
        w->from = a.from;
        next = ask_page(w, &a, &tick);
        if (!quiet && watch_random(w, 2))
            watch_change(w);
        a.tick = again ? w->now : tick;
        a.from = (uint32_t)next;
    } while (next > 0);
    return (next < 0 ? -1 : tick);
}

static int report(const watch_world_t *w)
{
    int missed = 0;

    for (uint32_t t = 0; t < w->tables; t++) {
        if (!w->pending[t])
            continue;
        printf("seed %llu: missed the change of table %u at tick %lld, "
            "made after the page from %u of watch %u\n",
            (unsigned long long)w->seed, t + 1, (long long)w->changed[t],
            w->made_from[t], w->made_pass[t]);
        missed = 1;
    }
    return (missed);
}

static int run_seed(uint64_t seed, bool again)
{
    watch_world_t w = {};
    uint32_t passes = 0;
    int64_t tick = 0;

    if (!watch_open(&w, seed)) {
        printf("seed %llu: the inspector did not open\n",
            (unsigned long long)seed);
        return (1);
    }
    passes = 2 + watch_random(&w, 6);
    for (w.pass = 0; tick >= 0 && w.pass <= passes; w.pass++)
        tick = watch_pass(&w, (uint32_t)tick, again, w.pass == passes);
    inspector_close(w.in);
    return (tick < 0 ? 1 : report(&w));
}

int watch_rule_run(int count, char **words)
{
    uint64_t first = 0;
    uint64_t last = 0;
    int failed = 0;

    if (count != 5 || strcmp(words[1], "watch")
        || (strcmp(words[4], "first") && strcmp(words[4], "again")))
        return (2);
    first = strtoull(words[2], nullptr, 10);
    last = strtoull(words[3], nullptr, 10);
    for (uint64_t seed = first; seed <= last; seed++)
        failed += run_seed(seed, !strcmp(words[4], "again"));
    if (!failed)
        printf("%llu seeds hold\n", (unsigned long long)(last - first + 1));
    return (failed != 0);
}
