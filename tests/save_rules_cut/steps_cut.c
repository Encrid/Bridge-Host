/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rules_save.h"
#include "save.h"

static bool is_cut(const char *name)
{
    return (!strcmp(rule_reach()->cut, name));
}

void save_spend(save_texts_t *x, uint64_t steps)
{
    x->steps += steps;
    x->bad |= x->steps > save_most_steps() && !is_cut("limit");
}

uint32_t save_count_next(const save_type_t *t, uint64_t *steps,
    enum save_list list)
{
    save_seen_t seen = { .steps = is_cut("types") ? 0 : *steps };
    uint32_t count = save_list_fields(t, nullptr, &seen, list);

    *steps = seen.steps;
    return (count);
}

void save_spend_names(save_texts_t *x, const bridge_field_t *f)
{
    save_spend(x, x->t->described_count
        * (1 + (is_cut("names") ? 0 : (uint64_t)f->type_len
        / SAVE_STEP_NAME)));
}
