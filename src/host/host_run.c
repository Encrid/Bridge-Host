/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "host.h"
#include "os.h"

static void say_record(void *ud, const bridge_record_t *r)
{
    const char *identity = r->identity ? r->identity : "-";
    const char *system = r->system ? r->system : "-";
    host_t *h = ud;

    if (r->level <= h->dp.d.written)
        say("record[%d] %s/%s: %.*s %u %u\n", r->level, identity, system,
            (int)r->len, r->text, r->arg[0], r->arg[1]);
    h->counts.failed += r->level <= h->dp.d.failing;
    h->counts.said++;
}

static int run_round(host_t *h, int *did)
{
    int refused;
    int result = 0;

    *did = deploy_content_look(&h->ct,
        h->looked ? DEPLOY_LOOK_NOTICES : DEPLOY_LOOK_FIRST);
    h->looked = true;
    h->counts.said = 0;
    refused = *did < 0;
    for (uint32_t p = 0; p < h->dp.phase_count && !refused; p++) {
        result = run_phase(h, p);
        refused = result == 1;
        inspector_serve(h->serve);
    }
    h->round++;
    return (refused);
}

static bool make_world(host_t *h)
{
    bridge_config_t cfg = h->dp.d.world;

    cfg.abi = BRIDGE_HOST_ABI;
    cfg.backends = h->dp.backends;
    cfg.backend_count = h->dp.backend_count;
    cfg.phases = h->dp.phases;
    cfg.phase_count = h->dp.phase_count;
    cfg.order = h->dp.orders[ORDER_SYSTEMS].pairs;
    cfg.order_count = h->dp.orders[ORDER_SYSTEMS].count;
    cfg.ranges = h->dp.ranges;
    cfg.range_count = h->dp.range_count;
    cfg.clock = nullptr;
    cfg.clock_ud = nullptr;
    h->w = bridge_create(&cfg, say_record, h);
    h->ct.bridge = (deploy_bridge_t){ host_load, host_reload, host_unload,
        nullptr, host_ask, h };
    if (!h->w)
        say("bridge_create refused\n");
    return (h->w != nullptr);
}

static void end_run(host_t *h, bool spent)
{
    if (h->ended)
        say("ended at round %llu: a module asked for the end\n",
            (unsigned long long)h->round);
    else if (os_signal_is_caught())
        say("ended at round %llu: a signal stopped the run\n",
            (unsigned long long)h->round);
    else if (spent)
        say("ended after %u rounds, as many as it was given\n", h->dp.d.rounds);
    say_end(h);
    content_unload_all(&h->ct);
    say("destroyed: %d\n", bridge_destroy(h->w));
    host_inspect_close(h);
}

int run(host_t *h)
{
    const deployment_t *d = &h->dp.d;
    int refused = 0;
    bool spent = false;
    int did = 1;

    if (!make_world(h))
        return (1);
    refused = !host_inspect_open(h);
    while (!refused && !h->ended && !os_signal_is_caught()
        && (d->live == BRIDGE_TRUE || did || h->counts.said) && !spent) {
        spent = !host_has_rounds(d->rounds, h->round);
        refused = !spent && run_round(h, &did);
        if (!refused && d->live != BRIDGE_TRUE && !did && !h->counts.said) {
            did = look(&h->ct, DEPLOY_LOOK_ALL);
            refused = did < 0;
        }
    }
    end_run(h, spent);
    return (refused || h->counts.failed || h->ct.failed ? 1 : 0);
}
