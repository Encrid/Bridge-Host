/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "deploy_test.h"
#include "file_bytes.h"
#include "rows.h"

static const char *get_word(const void *ud, uint32_t at)
{
    char *const *words = ud;

    return (words[at]);
}

static int run_state(deploy_t *d, const char *path)
{
    deploy_module_t m = { .path = path };
    manifest_made_t made = {};
    bridge_artifact_t a = {};
    char *bytes = read_whole(path, &m.len);
    const char *why = bytes ? manifest_read((const unsigned char *)bytes,
        m.len, &m.who) : "cannot read it";
    int load = -1;

    m.bytes = (const unsigned char *)bytes;
    if (why)
        printf("not a module: %s\n", why);
    else
        load = deploy_state(d, &m, &made, &a);
    show_artifact(&a, load);
    manifest_free(&made);
    free(bytes);
    return (load < 0);
}

static int run_deploy(int count, char **words)
{
    deploy_t *d = deploy_open(words[2], "copies");
    const deploy_found_t found = { &words[3], (uint32_t)(count - 3),
        get_word };
    int status = d ? 0 : 1;

    if (d && !strcmp(words[1], "open"))
        show_view(d);
    if (d && !strcmp(words[1], "state"))
        status = count == 4 ? run_state(d, words[3]) : 2;
    if (d && !strcmp(words[1], "unfound"))
        printf("refused %u\n", deploy_unfound(d, &found));
    deploy_close(d);
    return (status);
}

static int run(int count, char **words)
{
    if (count < 3)
        return (2);
    if (!strcmp(words[1], "files"))
        return (run_files(count, words));
    return (run_deploy(count, words));
}

int main(void)
{
    return (rows_run(run));
}
