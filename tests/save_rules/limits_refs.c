/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "limits.h"
#include "rules_save.h"

uint32_t limit_draw_roots(void)
{
    return (1U << rule_reach()->index / 2 % 3);
}

uint64_t limit_share(uint32_t roots, bool many)
{
    return (rule_reach()->steps / roots + many);
}

static void describe_refs(uint32_t roots, uint32_t wide, uint32_t left)
{
    limit_t *l = limit_get();

    limit_clear(2);
    l->row_types = roots;
    l->rows[0] = 0;
    l->types[1].size = 8;
    limit_add(1, BRIDGE_FIELD_REF_KEEP, 0, 0);
    for (uint32_t f = 1; f < wide; f++)
        limit_add(1, BRIDGE_FIELD_UINT8, 0, 0);
    l->types[0].size = left / wide * 8;
    limit_add(0, BRIDGE_FIELD_STRUCT, 0, left / wide);
    for (uint32_t f = 0; f < left % wide; f++)
        limit_add(0, BRIDGE_FIELD_UINT8, 0, 0);
    limit_describe(2);
}

const char *seed_refs(uint64_t x, bool mutant)
{
    const bool many = rule_reach()->index % 2;
    const uint32_t roots = limit_draw_roots();
    const uint32_t wide = 1 + (uint32_t)(rule_next(&x) % LIMIT_FIELDS);
    const uint32_t left = (uint32_t)limit_share(roots, many) - 3;

    describe_refs(roots, wide, left);
    rule_reach()->counts[many]++;
    if (limit_is_taken() != (!many != mutant))
        return ("the types of a save are not refused for their many "
            "references");
    describe_refs(roots, wide, left - wide);
    if (roots == 1 && limit_opens() == many)
        return ("a world opens with a type that no save takes");
    return (nullptr);
}
