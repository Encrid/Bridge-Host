/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rows.h"
#include "rb.h"

static rb_t *get_base(void)
{
    static rb_t base;

    return (&base);
}

static void serve(rb_t *rb, const char *op)
{
    char why[NET_WHY_MOST] = "";

    if (!strcmp(op, "f") && bridge_run_phase(rb->server.w, "update"))
        printf("server frame refused\n");
    if (!strcmp(op, "step") && net_server_step(rb->s, ++rb->step, why))
        printf("step: refused: %s\n", why);
    if (!strncmp(op, "kill:", 5))
        rb_edit(rb, BRIDGE_EDIT_DESTROY, (uint32_t)atoi(op + 5), 0);
    if (!strncmp(op, "set:", 4))
        rb_edit(rb, BRIDGE_EDIT_ATTACH, (uint32_t)atoi(op + 4),
            (uint32_t)atoi(strchr(op + 4, ':') ? strchr(op + 4, ':') + 1
            : "0"));
    if (!strcmp(op, "sshow"))
        rb_show(rb, rb->server.w, "server");
    if (!strncmp(op, "back:", 5) && rb->chain
        && net_chain_restore(rb->chain, strtoull(op + 5, nullptr, 10)))
        printf("back: refused\n");
}

static void take(rb_t *rb, const char *op)
{
    char why[NET_WHY_MOST] = "";

    if (!strcmp(op, "g") && bridge_run_phase(rb->client.w, "update"))
        printf("client frame refused\n");
    if (!strcmp(op, "r") && (rb_run(rb->client.w, ++rb->now, nullptr)
        || (rb->chain && net_chain_keep(rb->chain, rb->now))))
        printf("client run refused\n");
    if (!strcmp(op, "pump") && net_client_pump(rb->c))
        printf("pump: refused\n");
    if (!strcmp(op, "apply")
        && net_client_apply(rb->c, rb->chain, rb->now, why))
        printf("apply: refused: %s\n", why);
    if (!strcmp(op, "show"))
        rb_show(rb, rb->client.w, "client");
}

static int run(int count, char **words)
{
    rb_t *rb = calloc(1, sizeof(*rb));
    int i = 1;
    bool open = false;

    if (!rb)
        return (2);
    *rb = *get_base();
    rb->first = RB_FIRST;
    while (i < count && rb_option(rb, words[i]))
        i++;
    open = rb_open(rb);
    for (; open && i < count; i++) {
        serve(rb, words[i]);
        take(rb, words[i]);
    }
    rb_close(rb);
    free(rb);
    return (!open);
}

int main(int argc, char **argv)
{
    if (argc < 4)
        return (2);
    get_base()->backend = argv[1];
    get_base()->copies = argv[3];
    snprintf(get_base()->module, RB_PATH, "%s/ngrow%s", argv[2],
        LIBRARY_SUFFIX);
    snprintf(get_base()->look, RB_PATH, "%s/nlook%s", argv[2],
        LIBRARY_SUFFIX);
    return (rows_run(run));
}
