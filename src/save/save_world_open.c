/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>

#include "save.h"

bool save_world_fail(save_world_t *w, const char *why)
{
    snprintf(w->why, SAVE_WHY_MOST, "%s", why);
    return (false);
}

save_world_t *save_world_open(const save_reads_t *r, char *why)
{
    save_world_t *w = calloc(1, sizeof(*w));

    why[0] = '\0';
    if (!w) {
        snprintf(why, SAVE_WHY_MOST, "no memory");
        return (nullptr);
    }
    *w = (save_world_t){ .r = *r, .why = why };
    if (save_take_types(w) && save_take_rows(w) && save_check_texts(w))
        return (w);
    save_world_close(w);
    return (nullptr);
}

void save_world_close(save_world_t *w)
{
    if (!w)
        return;
    for (uint32_t i = 0; w->described && i < w->type_count; i++)
        free(w->described[i].at);
    free(w->described);
    free(w->sets);
    free(w->marks);
    free(w->types);
    free(w->texts);
    free(w->rows);
    free(w->first);
    free(w->counts);
    free(w->tables);
    free(w->edits);
    free(w->values);
    free(w);
}
