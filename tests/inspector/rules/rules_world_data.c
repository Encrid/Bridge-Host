/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rules_world.h"

static int take_line(refusal_t *r, char *line)
{
    char *request = strchr(line, '\t');
    char *error = request ? strchr(request + 1, '\t') : nullptr;
    char *end = error ? strchr(error + 1, '\n') : nullptr;
    unsigned int fault = 0;
    unsigned int page = 0;
    unsigned int room = 0;

    if (!error || sscanf(line, "%u %u %u", &fault, &page, &room) != 3)
        return (1);
    *request++ = '\0';
    *error++ = '\0';
    if (end)
        *end = '\0';
    *r = (refusal_t){ (int)fault, page, room, request, error };
    return (0);
}

int world_read_refusals(world_rules_t *w, const char *path)
{
    FILE *f = fopen(path, "r");
    size_t used = 0;
    char *line = w->text;

    if (!f)
        return (printf("no refusal file\n"), 1);
    while (w->refusal_count < REFUSALS_MOST && used < REFUSALS_TEXT - 1
        && fgets(line, (int)(REFUSALS_TEXT - used), f)) {
        used += strlen(line) + 1;
        if (take_line(&w->refusals[w->refusal_count], line))
            return ((void)fclose(f), printf("a bad refusal line\n"), 1);
        w->refusal_count++;
        line = w->text + used;
    }
    (void)fclose(f);
    return (w->refusal_count ? 0 : (printf("no refusals\n"), 1));
}
