/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "states.h"

static void check_module(states_t *g)
{
    g->got = (states_log_t){};
    g->due = (states_log_t){};
    g->config = (states_log_t){};
    states_draw_module();
    states_draw_words();
    states_make_file();
    if (manifest_read(g->file, g->file_len, &g->who))
        states_fail("the words of a module are refused");
    states_check_state();
    states_check_keys();
    states_free_module();
}

void states_check_seed(uint64_t seed, bool values)
{
    states_t *g = states_get();

    g->x = seed;
    g->failed = false;
    if (values)
        states_check_values();
    for (uint32_t i = 0; !values && !g->failed && i < 12; i++)
        check_module(g);
}
