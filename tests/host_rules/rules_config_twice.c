/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "config.h"
#include "rules_config.h"

static uint32_t count_keys(uint64_t *s, uint32_t index)
{
    uint32_t keys = 1 + (uint32_t)(rules_next(s) % 20);

    if (index == 0)
        keys = 1;
    if (index == 1)
        keys = 20;
    return (keys);
}

static uint32_t write_twice(const rules_try_t *t, char *path)
{
    static char text[RULES_TEXT];
    uint64_t s = t->seed | 1;
    uint32_t keys = count_keys(&s, t->index);
    uint32_t again = (uint32_t)(rules_next(&s) % keys);
    size_t used = 0;

    for (uint32_t i = 0; i < keys; i++)
        used += (size_t)snprintf(text + used, RULES_TEXT - used,
            "k%u = %u\n", i, (uint32_t)(rules_next(&s) % 1000));
    snprintf(text + used, RULES_TEXT - used, "k%u = 1\n",
        t->mutant ? keys : again);
    rules_make_path(path, RULES_PATH, "rules_twice.toml");
    return (rules_put_file(path, text) ? keys : 0);
}

bool rules_twice(rules_try_t *t)
{
    char path[RULES_PATH];
    char want[RULES_PATH + 64];
    uint32_t keys = write_twice(t, path);
    config_t c = {};
    bool read = false;

    if (!keys)
        return (strcpy(t->fault, "cannot write the file"), false);
    rules_hear_clear();
    read = config_read(&c, path);
    config_free(&c);
    snprintf(want, sizeof(want), "refused: %s:%u: a key stated twice\n",
        path, keys + 1);
    t->reach[TWICE_ONE] += keys == 1;
    t->reach[TWICE_TWENTY] += keys == 20;
    if (read || !strstr(rules_heard()->text, want))
        return (snprintf(t->fault, RULES_FAULT, "no line: %.200s", want),
            false);
    t->reach[TWICE_REFUSED]++;
    return (true);
}
