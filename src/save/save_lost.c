/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "save.h"

static void put_lost(save_load_t *l, const char *name, uint32_t len)
{
    size_t used = strlen(l->r->lost);

    snprintf(l->r->lost + used, sizeof(l->r->lost) - used, "%s'%.*s'",
        used ? ", " : "", (int)len, name);
}

int save_take_loss(save_load_t *l, const char *name, uint32_t len)
{
    const char *const *losses = l->c->losses;
    uint32_t k = 0;

    while (k < l->c->loss_count && (strlen(losses[k]) != len
        || memcmp(losses[k], name, len)))
        k++;
    if (k == l->c->loss_count)
        return (save_fail(l, "a loss that the list lacks: %.*s", (int)len,
            name));
    l->used[k] = true;
    l->r->losses++;
    put_lost(l, name, len);
    return (0);
}

int save_take_losses(save_load_t *l, const save_type_in_t *t,
    const char *text)
{
    const char *next = text;
    const char *end = nullptr;
    int failed = 0;

    while (next && *next == '\'' && !failed) {
        text = next;
        end = strchr(text + 1, '\'');
        next = end ? save_next_loss(end + 1) : nullptr;
        if (next)
            failed = save_take_loss(l, text + 1, (uint32_t)(end - text - 1));
    }
    if (failed || (next && !*next))
        return (failed);
    return (save_fail(l, "the losses of %.*s do not read: %s",
        (int)t->name_len, t->name, text));
}
