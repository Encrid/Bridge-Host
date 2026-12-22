/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rows.h"
#include "rig.h"

static int run(int count, char **words)
{
    rig_t *r = nullptr;
    bool open = false;
    int i = 1;

    if (count == 2 && !strncmp(words[1], "mix:", 4))
        return (rig_mix(words[1] + 4));
    r = calloc(1, sizeof(*r));
    if (!r)
        return (2);
    rig_defaults(r);
    while (i < count && (rig_set(r, words[i]) || rig_set_ref(r, words[i])))
        i++;
    open = rig_open(r);
    for (; open && i < count; i++)
        if (!rig_op(r, words[i]))
            printf("word: %s: not known\n", words[i]);
    rig_close(r);
    free(r);
    return (!open);
}

int main(void)
{
    return (rows_run(run));
}
