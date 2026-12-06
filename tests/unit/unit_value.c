/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "unit.h"

void unit_check_wholes(unit_t *u)
{
    value_t five = { .kind = MANIFEST_WHOLE, .whole = 5 };
    value_t zero = { .kind = MANIFEST_WHOLE, .whole = 0 };
    value_t big = { .kind = MANIFEST_WHOLE, .whole = 5000000000 };
    value_t flag = { .kind = MANIFEST_FLAG, .flag = true };
    value_t real = { .kind = MANIFEST_REAL, .real = 1.5 };

    unit_check(u, !config_check_value(&five, CHECK_COUNT), "count ok");
    unit_check(u, config_check_value(&zero, CHECK_COUNT), "count low");
    unit_check(u, config_check_value(&big, CHECK_COUNT), "count high");
    unit_check(u, config_check_value(&flag, CHECK_COUNT), "count flag");
    unit_check(u, !config_check_value(&flag, CHECK_FLAG), "flag ok");
    unit_check(u, config_check_value(&five, CHECK_FLAG), "flag whole");
    unit_check(u, config_check_value(&real, CHECK_COUNT), "real no");
    unit_check(u, !config_check_value(&real, CHECK_SETTING), "real ok");
    unit_check(u, config_check_value(&zero, CHECK_LEVEL), "level low");
    unit_check(u, config_check_value(&(value_t){ .kind = MANIFEST_WHOLE,
        .whole = 8 }, CHECK_LEVEL), "level high");
}

void unit_check_texts(unit_t *u)
{
    value_t word = { .kind = MANIFEST_TEXT, .text = (char *)"x" };
    value_t empty = { .kind = MANIFEST_TEXT, .text = (char *)"" };
    value_t none = { .kind = MANIFEST_TEXT, .text = (char *)"none" };
    value_t other = { .kind = MANIFEST_TEXT, .text = (char *)"other" };
    value_t ail = { .kind = MANIFEST_TEXT, .text = (char *)"ail" };
    value_t fai = { .kind = MANIFEST_TEXT, .text = (char *)"fai" };
    value_t fail = { .kind = MANIFEST_TEXT, .text = (char *)"fail" };

    unit_check(u, !config_check_value(&word, CHECK_TEXT), "text ok");
    unit_check(u, config_check_value(&empty, CHECK_TEXT), "text empty");
    unit_check(u, !config_check_value(&empty, CHECK_SETTING), "setting empty");
    unit_check(u, !config_check_value(&none, CHECK_LIMIT), "limit word");
    unit_check(u, config_check_value(&other, CHECK_LIMIT), "limit other");
    unit_check(u, config_check_value(&ail, CHECK_ERROR), "error ail");
    unit_check(u, config_check_value(&fai, CHECK_ERROR), "error fai");
    unit_check(u, config_check_value(&empty, CHECK_ERROR), "error empty");
    unit_check(u, config_check_value(&word, CHECK_ERROR), "error word");
    unit_check(u, !config_check_value(&fail, CHECK_ERROR), "error fail");
    unit_check(u, config_check_value(&(value_t){ .kind = MANIFEST_FLAG,
        .flag = true }, CHECK_AUTHOR), "author");
}

void unit_check_names(unit_t *u)
{
    value_t names[2] = { { .kind = MANIFEST_TEXT, .text = (char *)"a" },
        { .kind = MANIFEST_TEXT, .text = (char *)"b" } };
    value_t bad[1] = { { .kind = MANIFEST_WHOLE, .whole = 1 } };
    value_t miss[2] = { { .kind = MANIFEST_TEXT, .text = (char *)"a" },
        { .kind = MANIFEST_TEXT, .text = (char *)"" } };
    value_t good = { .kind = MANIFEST_LIST, .items = names, .count = 2 };
    value_t none = { .kind = MANIFEST_LIST, .items = bad, .count = 1 };
    value_t gap = { .kind = MANIFEST_LIST, .items = miss, .count = 2 };

    unit_check(u, !config_check_value(&good, CHECK_NAMES), "names ok");
    unit_check(u, config_check_value(&none, CHECK_NAMES), "names whole");
    unit_check(u, config_check_value(&gap, CHECK_NAMES), "names empty");
    unit_check(u, config_check_value(&(value_t){ .kind = MANIFEST_WHOLE,
        .whole = 1 }, CHECK_NAMES), "names scalar");
    unit_check(u, !config_check_value(&good, CHECK_NAMES_NONE),
        "names none list");
}

void unit_check_pairs(unit_t *u)
{
    value_t names[2] = { { .kind = MANIFEST_TEXT, .text = (char *)"a" },
        { .kind = MANIFEST_TEXT, .text = (char *)"b" } };
    value_t bad[1] = { { .kind = MANIFEST_WHOLE, .whole = 1 } };
    value_t good = { .kind = MANIFEST_LIST, .items = names, .count = 2 };
    value_t none = { .kind = MANIFEST_LIST, .items = bad, .count = 1 };
    value_t pair = { .kind = MANIFEST_LIST, .items = &good, .count = 1 };
    value_t trio[3] = { names[0], names[1], names[0] };
    value_t wide = { .kind = MANIFEST_LIST, .items = trio, .count = 3 };
    value_t pair3 = { .kind = MANIFEST_LIST, .items = &wide, .count = 1 };

    unit_check(u, !config_check_value(&pair, CHECK_PAIRS), "pairs ok");
    unit_check(u, config_check_value(&(value_t){ .kind = MANIFEST_LIST },
        CHECK_PAIRS), "pairs empty");
    unit_check(u, config_check_value(&none, CHECK_PAIRS), "pairs scalars");
    unit_check(u, config_check_value(&pair3, CHECK_PAIRS), "pairs trio");
    unit_check(u, config_check_value(&(value_t){}, CHECK_PAIRS), "pairs none");
    unit_check(u, config_check_value(&good, CHECK_PAIRS), "pairs names");
}
