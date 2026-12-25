/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

static bool is_value(const toml_t *t)
{
    const entry_t *e = t->entries;

    return (t->count && e->depth == 1 && e->value.kind != MANIFEST_TABLE);
}

static bool lacks_memory(const toml_t *t)
{
    return (t->why && !strcmp(t->why, "no memory left"));
}

bool state_parse([[maybe_unused]] void *ud, const char *raw, value_t *v)
{
    size_t size = strlen(raw) + sizeof("v = \n");
    char *text = host_calloc(size, 1);
    toml_t t = {};
    bool lost = false;

    if (!text)
        return (false);
    snprintf(text, size, "v = %s\n", raw);
    if (toml_read(text, &t, 1) && is_value(&t)) {
        *v = t.entries[0].value;
        t.entries[0].value = (value_t){};
        free(text);
    } else {
        *v = (value_t){ .kind = MANIFEST_TEXT, .text = text };
        memcpy(text, raw, strlen(raw) + 1);
        lost = lacks_memory(&t);
    }
    toml_free(&t);
    return (!lost);
}
