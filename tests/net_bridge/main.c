/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>

#include "rows.h"
#include "nb.h"

static nb_t *get_base(void)
{
    static nb_t base;

    return (&base);
}

static void run_world(nb_t *nb, const char *op, uint64_t n)
{
    if (*op == 'f' && bridge_run_phase(nb->w, "update"))
        printf("frame refused\n");
    if (*op == 'F')
        printf("switch: %d\n", bridge_set_system(nb->w, 0, n == 1));
}

static void run_op(nb_t *nb, net_chain_t *c, const char *op)
{
    char *end = nullptr;
    const uint64_t n = strtoull(op + 1, &end, 10);

    run_world(nb, op, n);
    if (*op == 'k')
        printf("keep %llu: %d\n", (unsigned long long)n, net_chain_keep(c, n));
    if (*op == 'r')
        printf("restore %llu: %d\n", (unsigned long long)n,
            net_chain_restore(c, n));
    if (*op == 'l')
        nb_link(c, n);
    if (*op == 's')
        nb_sum(nb, c, n);
    if (*op == 'a')
        nb_apply(nb, c, n);
    if (*op == 'j')
        nb_join(nb, c, n);
    if (*op == 'x' && *end == '@')
        nb_flip(nb, c, n, strtoull(end + 1, nullptr, 10));
}

static int run(int count, char **words)
{
    nb_t nb = *get_base();
    net_chain_config_t cfg = {};
    net_world_t w = {};
    char why[NET_WHY_MOST] = "";
    net_chain_t *c = nullptr;

    if (count < 3 || !nb_open(&nb, true))
        return (2);
    cfg = (net_chain_config_t){ (uint32_t)strtoul(words[1], nullptr, 10),
        (uint32_t)strtoul(words[2], nullptr, 10) };
    w = nb_world(&nb);
    c = net_chain_open(&cfg, &w, why);
    if (!c)
        printf("open: %s\n", why);
    for (int i = 3; c && i < count; i++)
        run_op(&nb, c, words[i]);
    net_chain_close(c);
    (void)bridge_destroy(nb.w);
    return (c == nullptr);
}

int main(int argc, char **argv)
{
    if (argc < 4)
        return (2);
    get_base()->backend = argv[1];
    get_base()->copies = argv[3];
    snprintf(get_base()->module, NB_PATH, "%s/ngrow%s", argv[2],
        LIBRARY_SUFFIX);
    return (rows_run(run));
}
