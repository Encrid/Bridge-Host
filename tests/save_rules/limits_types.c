/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "limits.h"

limit_t *limit_get(void)
{
    static limit_t limit;

    return (&limit);
}

const char *limit_name(uint32_t type)
{
    static const char *const NAMES[LIMIT_TYPES] = { "t:A", "t:B", "t:C",
        "t:D", "t:E", "t:F", "t:G", "t:H" };

    return (NAMES[type]);
}

void limit_clear(uint32_t types)
{
    limit_t *l = limit_get();

    *l = (limit_t){};
    l->rows[0] = 1;
    l->row_types = 1;
    for (uint32_t i = 0; i < types; i++)
        l->types[i] = (fake_type_t){ limit_name(i), BRIDGE_STRUCT, 0,
            BRIDGE_TABLE, l->fields[i], 0, 0 };
}

fake_field_t *limit_add(uint32_t type, enum bridge_field_kind kind,
    uint32_t offset, uint32_t count)
{
    limit_t *l = limit_get();
    fake_field_t *f = &l->fields[type][l->types[type].field_count];

    l->types[type].field_count++;
    *f = (fake_field_t){ "f", kind, offset, count,
        kind == BRIDGE_FIELD_STRUCT ? limit_name(type + 1) : nullptr };
    return (f);
}

void limit_describe(uint32_t types)
{
    limit_t *l = limit_get();

    for (uint32_t i = 0; i < types; i++)
        l->set[i] = (bridge_buffer_t){ l->room[i],
            fake_describe(&l->types[i], l->room[i]) };
    l->type = (save_type_t){ l->set, types, 0 };
}
