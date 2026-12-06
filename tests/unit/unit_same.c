/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "say.h"
#include "unit.h"

void unit_compare_scalars(unit_t *u)
{
    value_t five = { .kind = MANIFEST_WHOLE, .whole = 5 };
    value_t six = { .kind = MANIFEST_WHOLE, .whole = 6 };
    value_t x = { .kind = MANIFEST_TEXT, .text = (char *)"x" };
    value_t y = { .kind = MANIFEST_TEXT, .text = (char *)"y" };

    unit_check(u, !toml_is_same(&(value_t){ .kind = MANIFEST_WHOLE }, &x),
        "same kind");
    unit_check(u, toml_is_same(&x, &(value_t){ .kind = MANIFEST_TEXT,
        .text = (char *)"x" }), "same text");
    unit_check(u, !toml_is_same(&x, &y), "diff text");
    unit_check(u, !toml_is_same(&(value_t){ .kind = MANIFEST_FLAG,
        .flag = true }, &(value_t){ .kind = MANIFEST_FLAG }), "diff flag");
    unit_check(u, toml_is_same(&five, &(value_t){ .kind = MANIFEST_WHOLE,
        .whole = 5 }), "same whole");
    unit_check(u, !toml_is_same(&five, &six), "diff whole");
    unit_check(u, toml_is_same(&(value_t){ .kind = MANIFEST_REAL, .real = 1.5 },
        &(value_t){ .kind = MANIFEST_REAL, .real = 1.5 }), "same real");
    unit_check(u, !toml_is_same(&(value_t){ .kind = MANIFEST_REAL,
        .real = 1.5 }, &(value_t){ .kind = MANIFEST_REAL, .real = 2.5 }),
        "diff real");
}

void unit_compare_lists(unit_t *u)
{
    value_t two[2] = { { .kind = MANIFEST_WHOLE, .whole = 5 },
        { .kind = MANIFEST_WHOLE, .whole = 6 } };
    value_t three[2] = { { .kind = MANIFEST_WHOLE, .whole = 5 },
        { .kind = MANIFEST_WHOLE, .whole = 7 } };
    value_t la = { .kind = MANIFEST_LIST, .items = two, .count = 2 };
    value_t lb = { .kind = MANIFEST_LIST, .items = two, .count = 2 };
    value_t lc = { .kind = MANIFEST_LIST, .items = three, .count = 2 };
    value_t ld = { .kind = MANIFEST_LIST, .items = two, .count = 1 };

    unit_check(u, toml_is_same(&la, &lb), "same list");
    unit_check(u, !toml_is_same(&la, &lc), "diff item");
    unit_check(u, !toml_is_same(&la, &ld), "diff count");
}

void unit_say_values(const char *word)
{
    value_t items[3] = { { .kind = MANIFEST_WHOLE, .whole = 100 },
        { .kind = MANIFEST_WHOLE, .whole = 200 },
        { .kind = MANIFEST_WHOLE, .whole = 300 } };
    value_t all[5] = { { .kind = MANIFEST_TEXT, .text = (char *)word },
        { .kind = MANIFEST_WHOLE, .whole = 42 },
        { .kind = MANIFEST_REAL, .real = 3.5 },
        { .kind = MANIFEST_FLAG, .flag = true },
        { .kind = MANIFEST_LIST, .items = items, .count = 3 } };

    toml_say(&(value_t){ .kind = MANIFEST_LIST, .items = all, .count = 5 });
    say("\n");
    toml_say(&(value_t){ .kind = MANIFEST_FLAG, .flag = false });
    say("\n");
    toml_say(&(value_t){ .kind = MANIFEST_TABLE });
    say("\n");
}
