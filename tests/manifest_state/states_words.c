/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "states.h"

void states_add_word(const char *key, const char *value)
{
    states_t *g = states_get();

    if (g->word_count == STATES_WORDS) {
        states_fail("too many words");
        return;
    }
    snprintf(g->words[g->word_count], sizeof(g->words[0]), "%s=%s", key,
        value);
    g->word_count++;
}

static void add_settings(void)
{
    const states_t *g = states_get();
    const states_entry_t *e = &g->entries[STATES_LISTS];
    char all[STATES_WORD * STATES_SETTINGS] = "";

    if (states_pick(4) == 0)
        strcat(all, " ");
    for (uint32_t i = 0; i < g->setting_count; i++, e++) {
        strcat(all, e->name[0] ? e->name + 7 : g->entries[STATES_LISTS].name
            + 7);
        strcat(all, states_pick(3) ? " " : "  ");
    }
    if (g->setting_count || states_pick(2))
        states_add_word("settings", all);
}

static void add_who(void)
{
    static const char *const FLAGS[] = { "false", "true" };
    const bool all = !states_get()->spoilt;
    char abi[16] = "";

    snprintf(abi, sizeof(abi), "%u", 1 + states_pick(9));
    states_add_word("abi", abi);
    add_settings();
    if (all || states_pick(4))
        states_add_word("config", states_pick(9) || all ? "g:C" : "");
    if (all || states_pick(4))
        states_add_word("pinned", FLAGS[states_pick(2)]);
    if (all || states_pick(4))
        states_add_word("reloadable", FLAGS[states_pick(2)]);
    if (states_pick(2))
        states_add_word("scratchy", "5");
}

static void mix_words(void)
{
    states_t *g = states_get();
    char word[STATES_FILE / 16] = "";
    uint32_t to = 0;

    for (uint32_t i = g->word_count - 1; i > 1; i--) {
        to = 1 + states_pick(i);
        memcpy(word, g->words[i], sizeof(word));
        memcpy(g->words[i], g->words[to], sizeof(word));
        memcpy(g->words[to], word, sizeof(word));
    }
}

void states_draw_words(void)
{
    states_t *g = states_get();
    char at[STATES_WORD] = "";

    g->word_count = 1;
    snprintf(g->words[0], sizeof(g->words[0]), "m:x%u@1", states_pick(99));
    for (uint32_t i = 0; i < STATES_ENTRIES; i++)
        for (uint32_t k = 0; k < g->entries[i].own_count; k++) {
            snprintf(at, sizeof(at), "#%u.%u", i, k);
            states_add_word(g->entries[i].name, at);
        }
    add_who();
    mix_words();
}
