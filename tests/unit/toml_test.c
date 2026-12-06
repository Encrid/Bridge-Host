/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "rows.h"
#include "unit.h"

static int run(int argc, char **argv)
{
    unit_t u = {};

    unit_read_scalars(&u);
    unit_read_numbers(&u);
    unit_refuse_numbers(&u);
    unit_read_text(&u);
    unit_read_structure(&u);
    unit_refuse_structure(&u);
    unit_compare_scalars(&u);
    unit_compare_lists(&u);
    unit_say_values(argc > 1 ? argv[1] : "hi");
    unit_match_prefix(&u);
    unit_check_wholes(&u);
    unit_check_texts(&u);
    unit_check_names(&u);
    unit_check_pairs(&u);
    printf("%s\n", u.fails ? "unit broken" : "unit ok");
    return (u.fails ? 1 : 0);
}

int main(int argc, char **argv)
{
    setvbuf(stdout, nullptr, _IONBF, 0);
    return (argc > 1 ? run(argc, argv) : rows_run(run));
}
