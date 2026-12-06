/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "deploy_test.h"
#include "rows.h"

static int run_deploy(char **words)
{
    const char *copies = strcmp(words[1], "nocopies") ? "copies" : nullptr;
    deploy_t *d = deploy_open(words[2], copies);

    if (d)
        show_view(d);
    deploy_close(d);
    return (d ? 0 : 1);
}

static int run(int count, char **words)
{
    if (count < 3)
        return (2);
    if (!strcmp(words[1], "files"))
        return (run_files(count, words));
    if (!strcmp(words[1], "content") && (count == 4 || count == 6))
        return (run_content(count, words));
    if (count != 3)
        return (2);
    return (run_deploy(words));
}

int main(void)
{
    return (rows_run(run));
}
