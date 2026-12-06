/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "unit.h"

void unit_read_scalars(unit_t *u)
{
    unit_take(u, "\xEF\xBB\xBF" "a = 1\n");
    unit_take(u, "a = 1\n");
    unit_take(u, "a = 1");
    unit_take(u, "# comment\n");
    unit_take(u, "\n");
    unit_take(u, "   ");
    unit_take(u, "a = 1\r\n");
    unit_refuse(u, "a = 1\r", "line");
    unit_take(u, "a = 1  \n");
    unit_take(u, "a\t= 1\n");
    unit_take(u, "a = \"x\" # after\n");
    unit_take(u, "a = true\nb = false\n");
    unit_take(u, "a = 'single'\n");
    unit_take(u, "Key = 1\n");
    unit_take(u, "a1 = 1\n");
    unit_take(u, "a-b = 1\n");
    unit_take(u, "'quoted key' = 1\n");
    unit_take(u, "a.b.c = 1\n");
    unit_take(u, "a = 1\nb = 2\n");
    unit_take(u, "[t]\nx = 1\n");
}

void unit_read_numbers(unit_t *u)
{
    unit_take(u, "a = 0\n");
    unit_take(u, "a = 10\n");
    unit_take(u, "a = +0\n");
    unit_take(u, "a = -5\n");
    unit_take(u, "a = 1_000\n");
    unit_take(u, "a = 1.5\n");
    unit_take(u, "a = 1e3\n");
    unit_take(u, "a = 9223372036854775807\n");
    unit_take(u, "a = 1.000000000000000000000000000000000000000000000000000"
        "0000000000000000001\n");
}

void unit_refuse_numbers(unit_t *u)
{
    unit_refuse(u, "a = 1_\n", "number");
    unit_refuse(u, "a = +_1\n", "number");
    unit_refuse(u, "a = 01\n", "number");
    unit_refuse(u, "a = 12:30\n", "number");
    unit_refuse(u, "a = 12x\n", "number");
    unit_refuse(u, "a = +\n", "number");
    unit_refuse(u, "a = 1-2\n", "number");
    unit_refuse(u, "a = 99999999999999999999999\n", "number");
    unit_refuse(u, "a = 1.\n", "number");
    unit_refuse(u, "a = 1.2.3\n", "number");
    unit_refuse(u, "a = +e5\n", "number");
    unit_refuse(u, "a = 1111111111111111111111111111111111111111"
        "11111111111111111111111111\n", "number");
}

void unit_read_text(unit_t *u)
{
    unit_take(u, "a = \"\"\n");
    unit_take(u, "a = \"d\\u00e9f\"\n");
    unit_take(u, "a = \"\\u0041\"\n");
    unit_take(u, "a = \"\\U0001F600\"\n");
    unit_take(u, "a = \"tab\\there\"\n");
    unit_take(u, "a = \"d\\\"q\"\n");
    unit_take(u, "a = \"\\uE000\"\n");
    unit_take(u, "a = 'x\\y'\n");
    unit_refuse(u, "a = \"\\uxy\"\n", "escape");
    unit_refuse(u, "a = \"\\U00110000\"\n", "character");
    unit_refuse(u, "a = \"\\uD800\"\n", "character");
    unit_refuse(u, "a = \"\\q\"\n", "escape");
    unit_refuse(u, "a = \"x\\", "escape");
    unit_refuse(u, "a = \"\"\"multi\n", "lines");
    unit_refuse(u, "a = \"open\n", "end");
    unit_refuse(u, "a = \"noclose", "end");
}
