/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "states.h"

static const manifest_rule_t RULES[] = {
    [MANIFEST_CHECK_FLAG] = { 1, 0, 0, "", "true or false" },
    [MANIFEST_CHECK_COUNT] = { 2, 1, UINT32_MAX, "",
        "a whole number, from 1" },
    [MANIFEST_CHECK_LIMIT] = { 2 | 8, 1, INT64_MAX, "none ",
        "a whole number, from 1, or \"none\"" },
    [MANIFEST_CHECK_LEVEL] = { 2, 1, 7, "", "a level, from 1 to 7" },
    [MANIFEST_CHECK_NAMES] = { 64, 0, 0, "", "a list of names" },
    [MANIFEST_CHECK_NAMES_NONE] = { 64 | 8, 0, 0, "none ",
        "a list of names, or \"none\"" },
    [MANIFEST_CHECK_ERROR] = { 8, 0, 0, "fail skip ",
        "\"fail\" or \"skip\"" },
    [MANIFEST_CHECK_TEXT] = { 16, 0, 0, "", "text" },
    [MANIFEST_CHECK_SETTING] = { 1 | 2 | 4 | 16 | 32 | 256, INT64_MIN,
        INT64_MAX, "", "text, a number, true or false, { path = \"...\" }, "
        "or a list of values of one kind" },
    [MANIFEST_CHECK_AUTHOR] = { 0, 0, 0, "",
        "only a module's author states it, in its file" },
    [MANIFEST_CHECK_SPLIT] = { 2, 1, 255, "",
        "a whole number, from 1 to 255" }
};

static const states_key_t KEYS[STATES_KEYS] = {
    { "hot_reload", MANIFEST_CHECK_FLAG, 0 },
    { "on_error", MANIFEST_CHECK_ERROR, 0 },
    { "element_limit", MANIFEST_CHECK_LIMIT, -1 },
    { "max_system_failures", MANIFEST_CHECK_LIMIT, -1 },
    { "work_limit", MANIFEST_CHECK_LIMIT, -1 },
    { "memory_limit", MANIFEST_CHECK_LIMIT, -1 },
    { "init_timeout", MANIFEST_CHECK_LIMIT, -1 },
    { "reload_timeout", MANIFEST_CHECK_LIMIT, -1 },
    { "shutdown_timeout", MANIFEST_CHECK_LIMIT, -1 },
    { "log_level", MANIFEST_CHECK_LEVEL, 0 },
    { "split", MANIFEST_CHECK_SPLIT, 0 },
    { "scratch", MANIFEST_CHECK_COUNT, 0 },
    { "log_ring", MANIFEST_CHECK_COUNT, 0 },
    { "spans", MANIFEST_CHECK_COUNT, 0 },
    { "spawns", MANIFEST_CHECK_LIMIT, -2 },
    { "persistent", MANIFEST_CHECK_LIMIT, -2 },
    { "changes", MANIFEST_CHECK_LIMIT, -2 },
    { "losses", MANIFEST_CHECK_NAMES_NONE, -2 },
    { "read", MANIFEST_CHECK_NAMES, 0 },
    { "write", MANIFEST_CHECK_NAMES, 0 },
    { "abi", MANIFEST_CHECK_AUTHOR, 0 },
    { "config", MANIFEST_CHECK_AUTHOR, 0 },
    { "settings", MANIFEST_CHECK_AUTHOR, 0 },
    { "pinned", MANIFEST_CHECK_AUTHOR, 0 },
    { "reloadable", MANIFEST_CHECK_AUTHOR, 0 }
};

const manifest_rule_t *states_rule(enum manifest_check check)
{
    return (&RULES[check]);
}

const states_key_t *states_key(uint32_t at)
{
    return (&KEYS[at]);
}

const states_key_t *states_find_key(const char *name)
{
    for (uint32_t i = 0; i < STATES_KEYS; i++)
        if (!strcmp(KEYS[i].name, name))
            return (&KEYS[i]);
    return (nullptr);
}
