/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "states.h"

void states_check_setting(const manifest_value_t *v)
{
    static const uint8_t KINDS[] = { 0, BRIDGE_STRING, BRIDGE_INT,
        BRIDGE_FLOAT, BRIDGE_BOOL, BRIDGE_STRING, BRIDGE_STRING };
    const char *text = states_text();
    const bridge_setting_t s = manifest_get_setting("k", v, text);

    if (strcmp(s.key, "k") || s.kind != KINDS[v->kind]
        || (s.kind == BRIDGE_INT && s.v.i != v->whole)
        || (s.kind == BRIDGE_FLOAT && s.v.f != v->real)
        || (s.kind == BRIDGE_BOOL && s.v.b != v->flag)
        || (s.kind == BRIDGE_STRING && s.v.s != text))
        states_fail("a setting has another kind or value");
}
