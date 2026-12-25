/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "states.h"

static manifest_value_t get_word(const char *name)
{
    const char *text = "";
    const uint32_t count = states_count_words(name, &text);

    if (name[0] != 'p' && name[0] != 'r')
        return ((manifest_value_t){ .kind = MANIFEST_TEXT,
            .text = (char *)text });
    return ((manifest_value_t){ .kind = MANIFEST_FLAG,
        .flag = count && !strcmp(text, "true") });
}

static bool is_there(const char *name)
{
    const char *text = "";

    return (states_count_words(name, &text)
        && (name[0] != 'c' || text[0]));
}

bool states_due_words(void)
{
    static const char *const NAMES[] = { "config", "pinned", "reloadable",
        "settings" };
    static const uint32_t ORDER[] = { 0, 3, 1, 2 };
    manifest_value_t v = {};
    bool all = true;

    for (uint32_t i = 0; i < 3; i++) {
        if (is_there(NAMES[i]))
            continue;
        states_due_told(MANIFEST_TOLD_NO_WORD, NAMES[i], nullptr, nullptr);
        all = false;
    }
    for (uint32_t i = 0; i < 4; i++) {
        v = get_word(NAMES[ORDER[i]]);
        states_due_told(MANIFEST_TOLD_VALUE, NAMES[ORDER[i]], &v, nullptr);
    }
    return (all);
}
