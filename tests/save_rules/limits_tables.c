/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "limits.h"
#include "rules_save.h"

static bool holds_sum(save_world_t *w)
{
    const limit_t *l = limit_get();
    save_source_t s = {};
    uint32_t sum = 0;

    if (!w)
        return (false);
    s = save_world_source(w);
    for (uint32_t t = 0; t < l->row_types; t++)
        sum += l->rows[t];
    return (s.count_rows(s.ud, 0) == sum);
}

const char *seed_tables(uint64_t x, bool mutant)
{
    const save_reads_t r = limit_get_reads();
    char why[SAVE_WHY_MOST] = "";
    save_world_t *w = nullptr;
    bool wide = false;
    bool right = false;

    for (int i = 0; i < RULE_TRIALS; i++) {
        wide = !i || rule_next(&x) & 1;
        limit_draw_rows(&x, wide);
        rule_reach()->counts[wide]++;
        w = save_world_open(&r, why);
        right = wide ? !w && !strcmp(why, "the world holds more than 2^32 "
            "rows") : holds_sum(w);
        save_world_close(w);
        if (right == mutant)
            return ("the rows of the tables of a type have another sum");
    }
    return (nullptr);
}
