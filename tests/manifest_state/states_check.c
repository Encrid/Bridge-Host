/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "states.h"

static void same(const states_log_t *got, const char *what)
{
    const states_t *g = states_get();

    if (strcmp(got->text, g->due.text)) {
        states_fail(what);
        printf("got:\n%s\nnot:\n%s\n", got->text, g->due.text);
    }
}

void states_check_state(void)
{
    states_t *g = states_get();
    const manifest_host_t host = states_host();
    manifest_made_t made = {};
    const manifest_module_t m = { &host, &g->who, g->file, g->file_len,
        &made };
    bridge_module_config_t cfg = {};
    const bool due = states_due();
    const bool got = manifest_state(&m, &cfg);

    if (got != (due && !g->mutant))
        states_fail("the state is taken, or refused, and must not be");
    if (due)
        states_put(&g->due, "%s", g->config.text);
    if (got)
        states_put_config(&g->got, &cfg);
    same(&g->got, "the state tells or takes another value");
    manifest_free(&made);
    g->reach[due ? REACH_TAKEN : REACH_REFUSED]++;
}

static void put_due(const char *name)
{
    states_t *g = states_get();
    const states_key_t *k = states_find_key(name);
    const manifest_value_t *due = nullptr;

    g->got.len = 0;
    g->due.len = 0;
    states_put(&g->due, "key %s\n", name);
    states_put(&g->got, "key %s\n", name);
    if (k)
        due = states_due_find(name, k->check).value;
    if (due)
        states_put_value(&g->due, due);
}

static void check_key(const char *name)
{
    states_t *g = states_get();
    const manifest_host_t host = states_host();
    manifest_made_t made = {};
    const manifest_module_t m = { &host, &g->who, g->file, g->file_len,
        &made };
    const manifest_value_t *got = nullptr;

    put_due(name);
    got = manifest_state_key(&m, name);
    if (got)
        states_put_value(&g->got, got);
    same(&g->got, "a key has another value");
    manifest_free(&made);
}

void states_check_keys(void)
{
    const states_t *g = states_get();
    const char *name = nullptr;
    const char *value = nullptr;
    const char *due = nullptr;
    uint32_t count = 0;

    for (uint32_t i = 0; i < 12; i++) {
        name = states_pick(5) ? states_key(states_pick(STATES_KEYS))->name
            : g->entries[states_pick(STATES_ENTRIES)].name;
        check_key(name);
        count = manifest_get_value(g->file, g->file_len, name, &value);
        if (count != states_count_words(name, &due)
            || (count && strcmp(value, due)))
            states_fail("a key has another count of words, or value");
    }
}
