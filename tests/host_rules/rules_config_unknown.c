/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "config.h"
#include "rules_config.h"

static uint32_t write_unknown(const rules_try_t *t, char *path, char *key)
{
    static char text[RULES_TEXT];
    uint64_t s = t->seed | 1;
    uint32_t blank = (uint32_t)(rules_next(&s) % 20);
    size_t used = 0;

    blank = t->index == 0 ? 0 : blank;
    rules_make_key(&s, key, t->index);
    for (uint32_t i = 0; i < blank; i++)
        used += (size_t)snprintf(text + used, RULES_TEXT - used, "\n");
    snprintf(text + used, RULES_TEXT - used, "%s = 1\n",
        t->mutant ? "rounds" : key);
    rules_make_path(path, RULES_PATH, "rules_unknown.toml");
    return (rules_put_file(path, text) ? blank + 1 : 0);
}

static bool read_unknown(const char *path, uint32_t *refused)
{
    config_t c = {};

    rules_hear_clear();
    if (!config_read(&c, path)) {
        config_free(&c);
        return (false);
    }
    *refused = config_check(&c);
    config_free(&c);
    return (true);
}

static void count_unknown(const rules_try_t *t, const char *key,
    uint32_t line)
{
    t->reach[UNKNOWN_LONG] += strlen(key) > RULES_WHOLE_SAID;
    t->reach[UNKNOWN_SHORT] += strlen(key) <= RULES_WHOLE_SAID;
    t->reach[UNKNOWN_FIRST] += line == 1;
}

bool rules_unknown(rules_try_t *t)
{
    static char want[2048];
    char key[RULES_KEYS + 4];
    char path[RULES_PATH];
    uint32_t line = write_unknown(t, path, key);
    uint32_t refused = 0;

    if (!line || !read_unknown(path, &refused))
        return (strcpy(t->fault, "the file is not written or read"), false);
    count_unknown(t, key, line);
    snprintf(want, sizeof(want), "refused: %s:%u: %s: no key of "
        "Bridge-Host's or Bridge's\n", path, line, key);
    if (refused != 1)
        return (snprintf(t->fault, RULES_FAULT, "%u refused, not 1",
            refused), false);
    if (!strstr(rules_heard()->text, want))
        return (snprintf(t->fault, RULES_FAULT, "no whole line for a key "
            "of %zu bytes", strlen(key)), false);
    t->reach[UNKNOWN_REFUSED]++;
    return (true);
}
