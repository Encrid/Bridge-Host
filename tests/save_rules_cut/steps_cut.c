/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "limits.h"
#include "save.h"

void save_spend(save_texts_t *x, uint64_t steps)
{
    x->steps += steps;
    x->bad |= x->steps > SAVE_STEPS_MOST && !limit_get()->many;
}

void save_spend_names(save_texts_t *x, const bridge_field_t *)
{
    save_spend(x, x->t->described_count);
}
