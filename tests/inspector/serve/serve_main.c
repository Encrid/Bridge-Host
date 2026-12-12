/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rows.h"
#include "serve_test.h"

int serve_listen(char **words)
{
    int rows = 1;
    inspector_source_t source = serve_get_source(&rows);
    inspector_config_t c = { &source, 64, 1, 0, 0, 0, 0, nullptr };
    inspector_socket_t s = { { (uint8_t)atoi(words[2]),
        (uint8_t)atoi(words[3]), (uint8_t)atoi(words[4]),
        (uint8_t)atoi(words[5]) }, 0, atoi(words[6]) != 0, 0,
        (uint32_t)atoi(words[7]), (uint32_t)atoi(words[8]),
        (uint32_t)atoi(words[9]) };
    char why[INSPECTOR_WHY_MOST] = "";
    inspector_t *in = inspector_open(&c, why);
    inspector_server_t *v = in ? inspector_listen(in, &s, why) : nullptr;

    printf("listen: %s\n", v ? "taken" : why);
    if (v)
        printf("port: %s\n", inspector_get_port(v) ? "given" : "none");
    inspector_stop(v);
    inspector_close(in);
    return (v ? 0 : 1);
}

static int run_null(void)
{
    printf("serve: %d, port %u\n", inspector_serve(nullptr),
        inspector_get_port(nullptr));
    inspector_stop(nullptr);
    return (0);
}

static int run(int count, char **words)
{
    if (count == 10 && !strcmp(words[1], "listen"))
        return (serve_listen(words));
    if (count == 3 && !strcmp(words[1], "ask"))
        return (serve_ask(words[2]));
    if (count >= 5 && !strcmp(words[1], "post"))
        return (serve_post(words, count));
    if (count == 2 && !strcmp(words[1], "null"))
        return (run_null());
    return (2);
}

int main(int argc, char **argv)
{
    return (argc > 1 ? run(argc, argv) : rows_run(run));
}
