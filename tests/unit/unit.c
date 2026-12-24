/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "unit.h"

void unit_check(unit_t *u, bool cond, const char *what)
{
    if (!cond) {
        printf("unit FAIL: %s\n", what);
        u->fails++;
    }
}

void unit_take(unit_t *u, const char *text)
{
    toml_t t = {};

    unit_check(u, toml_read(text, &t, TOML_ALL), text);
    toml_free(&t);
}

void unit_refuse(unit_t *u, const char *text, const char *why)
{
    toml_t t = {};
    bool taken = toml_read(text, &t, TOML_ALL);

    unit_check(u, !taken, text);
    unit_check(u, !taken && t.why && strstr(t.why, why), why);
    toml_free(&t);
}
