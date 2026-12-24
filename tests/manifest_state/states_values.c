/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "states.h"

static void check(const manifest_value_t *v, const manifest_rule_t *rule,
    const manifest_rule_t *due)
{
    const char *got = manifest_check_value(v, rule);
    const char *why = states_allows(v, due) ? nullptr : due->why;

    if (states_get()->mutant)
        why = nullptr;
    if (!got != !why || (got && strcmp(got, why)))
        states_fail("a rule allows, or refuses, another value");
}

static void check_drawn(const manifest_value_t *v)
{
    static const char *const WORDS[] = { "", "one ", "one two ",
        "none fail skip " };
    const manifest_rule_t rule = { (uint16_t)states_pick(512),
        states_whole(), states_whole(), WORDS[states_pick(4)], "refused" };

    check(v, &rule, &rule);
}

static void check_key(const manifest_value_t *v)
{
    static const char *const OTHERS[] = { "", "ab", "abix", "scratc",
        "no" };
    const uint32_t at = states_pick(STATES_KEYS + 5);
    const char *name = at < STATES_KEYS ? states_key(at)->name
        : OTHERS[at - STATES_KEYS];
    const states_key_t *k = states_find_key(name);
    const char *got = manifest_check_key(name, v);
    const char *why = k ? states_rule(k->check)->why : "no key of a module";

    if (k && states_allows(v, states_rule(k->check)))
        why = nullptr;
    if (!got != !why || (got && strcmp(got, why)))
        states_fail("a key allows, or refuses, another value");
}

static void draw_any(manifest_value_t *v,
    [[maybe_unused]] enum manifest_check check)
{
    states_draw_value(v, 0);
}

void states_check_values(void)
{
    manifest_value_t v = {};
    enum manifest_check at = MANIFEST_CHECK_FLAG;

    for (uint32_t i = 0; i < 200; i++) {
        at = (enum manifest_check)(1 + states_pick(MANIFEST_CHECK_SPLIT));
        (states_pick(3) ? draw_any : states_draw_fit)(&v, at);
        check(&v, manifest_get_rule(at), states_rule(at));
        check_drawn(&v);
        check_key(&v);
        states_check_setting(&v);
        manifest_free_value(&v);
    }
}
