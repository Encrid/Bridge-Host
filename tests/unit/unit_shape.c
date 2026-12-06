/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "unit.h"

void unit_read_structure(unit_t *u)
{
    unit_take(u, "a = [1, 2, 3]\n");
    unit_take(u, "a = []\n");
    unit_take(u, "a = [\n1,\n# c\n2\n]\n");
    unit_take(u, "a = [1,\r\n2]\n");
    unit_take(u, "a = { x = 1, y = 2 }\n");
    unit_take(u, "a = { x = { y = 1 } }\n");
    unit_take(u, "a = {}\n");
    unit_take(u, "[a.b]\nx = 1\n[a]\ny = 2\n");
    unit_take(u, "a_b = 1\n");
    unit_refuse(u, "a = [1 2]\n", "list");
    unit_refuse(u, "a = [@]\n", "none");
    unit_refuse(u, "a = [ {x=1} ]\n", "list");
    unit_refuse(u, "a = { x }\n", "=");
    unit_refuse(u, "a = { = 1 }\n", "name");
    unit_refuse(u, "a = { x = @ }\n", "none");
    unit_refuse(u, "a = { x = 1", "}");
    unit_refuse(u, "a = { x=1, x=2 }\n", "twice");
}

void unit_refuse_structure(unit_t *u)
{
    unit_refuse(u, "[[t]]\n", "array");
    unit_refuse(u, "[]\n", "name");
    unit_refuse(u, "[t\n", "]");
    unit_refuse(u, "a = 1\n[a.b]\n", "value and a table");
    unit_refuse(u, "a = 1\na = 2\n", "twice");
    unit_refuse(u, "a = 1\nb = 2\na = 3\n", "twice");
    unit_refuse(u, "a.b.c = 1\na.b = 2\n", "value and a table");
    unit_refuse(u, "a~b = 1\n", "=");
    unit_refuse(u, "a 1\n", "=");
    unit_refuse(u, "= 1\n", "name");
    unit_refuse(u, "\"a = 1\n", "end");
    unit_refuse(u, "a = @\n", "none");
    unit_refuse(u, "a = fnord\n", "none");
    unit_refuse(u, "a = tru\n", "none");
    unit_refuse(u, "a = :\n", "none");
    unit_refuse(u, "a = !\n", "none");
    unit_refuse(u, "a = 1 b\n", "line");
}

void unit_match_prefix(unit_t *u)
{
    char *shallow[1] = { (char *)"a" };
    char *deep[2] = { (char *)"a", (char *)"b" };
    const char *const names[2] = { "a", "b" };
    entry_t one = { .key = shallow, .depth = 1 };
    entry_t two = { .key = deep, .depth = 2 };

    unit_check(u, !toml_has_prefix(&one, names, 2), "prefix deep");
    unit_check(u, toml_has_prefix(&two, names, 2), "prefix match");
    unit_check(u, !toml_has_prefix(&two, (const char *const[]){ "a", "c" }, 2),
        "prefix miss");
}
