/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rows.h"
#include "chain_test.h"

static enum fake_fault get_fault(const char *word)
{
    static const char *const NAMES[] = { "none", "tick", "size", "take",
        "sum", "apply", "late", "seed", "load", "nocall", "nojoin" };

    for (uint32_t i = 0; i < sizeof(NAMES) / sizeof(NAMES[0]); i++)
        if (!strcmp(word, NAMES[i]))
            return ((enum fake_fault)i);
    return (FAKE_NONE);
}

static void join(const net_chain_t *c, const fake_t *f, uint64_t step)
{
    fake_t other = { 0, 0, 0, 0, 0, f->fault, {} };
    net_world_t w = fake_world(&other);
    net_link_t link = {};
    char why[NET_WHY_MOST] = "";

    (void)net_chain_get_link(c, step, &link);
    if (net_join(&w, link.at, link.bytes, why))
        printf("join: refused: %s\n", why);
    else
        printf("join: 0, state %llu\n", (unsigned long long)other.state);
}

static void run_op(net_chain_t *c, fake_t *f, const char *op)
{
    const uint64_t n = strtoull(op + 1, nullptr, 10);

    if (*op == 'f' || *op == 'F') {
        f->state++;
        f->tick += *op == 'f';
    }
    if (*op == '!')
        f->fault = get_fault(op + 1);
    if (*op == 'k')
        chain_test_keep(c, f, n);
    if (*op == 'r')
        chain_test_restore(c, f, n);
    if (*op == 'l')
        chain_test_link(c, n);
    if (*op == 'j')
        join(c, f, n);
}

static int run(int count, char **words)
{
    fake_t f = { 0, 1, 0, 0, 0, FAKE_NONE, {} };
    net_chain_config_t cfg = {};
    net_world_t w = {};
    char why[NET_WHY_MOST] = "";
    net_chain_t *c = nullptr;

    if (count < 4)
        return (2);
    cfg = (net_chain_config_t){ (uint32_t)strtoul(words[1], nullptr, 10),
        (uint32_t)strtoul(words[2], nullptr, 10) };
    f.fault = get_fault(words[3]);
    w = fake_world(&f);
    c = net_chain_open(&cfg, &w, why);
    if (!c)
        printf("open: %s\n", why);
    for (int i = 4; c && i < count; i++)
        run_op(c, &f, words[i]);
    net_chain_close(c);
    return (c == nullptr);
}

int main(void)
{
    return (rows_run(run));
}
