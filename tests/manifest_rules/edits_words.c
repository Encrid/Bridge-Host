/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "edits.h"

static bool take_flag(bool *into, const char *value)
{
    *into = !strcmp(value, "true");
    return (*into || !strcmp(value, "false"));
}

static bool take_abi(int64_t *abi, const char *value)
{
    const size_t digits = strspn(value, "0123456789");

    *abi = 0;
    for (size_t i = 0; i < digits && *abi <= UINT32_MAX; i++)
        *abi = *abi * 10 + value[i] - '0';
    return (digits && !value[digits] && *abi <= UINT32_MAX);
}

static bool take(manifest_t *m, uint32_t at, const char *value)
{
    if (at == 0)
        return (take_abi(&m->abi, value));
    if (at == 1)
        m->config = value;
    if (at == 2)
        m->settings = value;
    if (at == 3)
        return (take_flag(&m->pinned, value));
    return (at < 4 || take_flag(&m->reloadable, value));
}

void edits_word(edits_due_t *due, const char *word)
{
    static const char *const KEYS[] = { "abi", "config", "settings",
        "pinned", "reloadable" };
    const size_t len = strcspn(word, "=");
    const int shown = len < 60 ? (int)len : 60;
    uint32_t at = 0;
    bool good = word[len];

    while (at < 5 && (strlen(KEYS[at]) != len || memcmp(KEYS[at], word, len)))
        at++;
    if (good && at < 5 && due->m.taken >> at & 1)
        (void)snprintf(due->why, sizeof(due->why), "states %s twice", KEYS[at]);
    else if (good && at < 5)
        good = take(&due->m, at, word + len + 1);
    due->m.taken |= (uint8_t)(at < 5 ? 1U << at : 0);
    if (!good)
        (void)snprintf(due->why, sizeof(due->why),
            "states a %.*s that cannot be", shown, word);
}

void edits_first(edits_due_t *due, const char *word)
{
    const char *why = "";

    if (strlen(word) > 127)
        why = "its identity has more than 127 bytes";
    if (!strchr(word, ':') || !strchr(word, '@') || strchr(word, '='))
        why = "its manifest does not begin with who it is";
    strcpy(due->why, why);
    due->m.identity = word;
}
