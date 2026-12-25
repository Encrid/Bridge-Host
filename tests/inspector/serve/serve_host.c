/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <time.h>

#include "serve_test.h"

static int64_t take_status(serve_host_t *h)
{
    int64_t left = h->end - time(nullptr);
    uint64_t nanos = left > 0 ? (uint64_t)left * SERVE_SECOND : 0;
    int64_t status = 0;

    if (!os_process_wait(h->p, nanos, &status))
        return (status < 0 ? SERVE_KILLED - status : status);
    printf("the host does not end\n");
    os_process_kill(h->p);
    return (SERVE_HUNG);
}

static int end_host(serve_host_t *h, const char *path)
{
    FILE *done = fopen(path, "wb");
    int64_t status = 0;

    if (done)
        fclose(done);
    while (serve_drain(h, true))
        continue;
    printf("%s", h->answers);
    status = take_status(h);
    os_process_free(h->p);
    return ((int)status);
}

int serve_host(char **words, int count)
{
    static serve_host_t h;
    const char *const argv[] = { words[2], words[3], nullptr };
    bool answered = false;
    int status = 1;

    h.end = time(nullptr) + SERVE_HOST_SECONDS;
    h.p = os_process_start(&(os_process_start_t){ .argv = argv,
        .folder = "." });
    if (!h.p)
        return (printf("the host does not start\n"), 1);
    serve_hear(&h);
    answered = serve_post(&h, words + 5, count - 5);
    status = end_host(&h, words[4]);
    return (status ? status : !answered);
}
