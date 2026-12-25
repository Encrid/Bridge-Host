/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "limits.h"
#include "rules_save.h"

static void put_name(text_t *t, uint32_t len, uint64_t *x)
{
    char *name = t->names[t->count];
    size_t used = strlen(t->text);

    for (uint32_t i = 0; i < len; i++)
        name[i] = (char)('a' + rule_next(x) % 26);
    memcpy(name, "t:A", 3);
    name[3] = (char)('a' + t->count);
    name[len] = 0;
    t->list[t->count++] = name;
    (void)snprintf(t->text + used, sizeof(t->text) - used, "%s'%s'",
        used ? ", " : "", name);
}

static int load_text(text_t *t, save_result_t *r)
{
    static uint8_t bytes[LIMIT_ROOM];
    limit_t *l = limit_get();
    save_source_t s = limit_get_source();
    save_target_t target = limit_get_target();
    save_load_config_t c = { bytes, 0, t->list, t->count, SAVE_NEW_IDS };

    limit_clear(1);
    l->types[0].size = 4;
    limit_add(0, BRIDGE_FIELD_UINT32, 0, 0);
    limit_describe(1);
    c.len = save_write(&s, bytes, sizeof(bytes));
    l->lost = t->text;
    l->lost_len = (int64_t)strlen(t->text);
    l->lost_len = l->lost_len < TEXT_CUT ? l->lost_len : TEXT_CUT;
    *r = (save_result_t){};
    return (save_load(&target, &c, r));
}

static const char *losses_trial(uint64_t *x, int trial, bool mutant)
{
    text_t t = {};
    save_result_t r;
    uint32_t count = trial ? (uint32_t)(rule_next(x) % 14) : 7;
    bool cut;
    bool gone = count && (!trial || rule_next(x) & 1);
    const char *want = "a loss that the list lacks: ";

    for (uint32_t i = 0; i < count; i++)
        put_name(&t, trial ? 4 + (uint32_t)(rule_next(x) % 36) : 36
            + (i == 5), x);
    cut = strlen(t.text) >= TEXT_CUT;
    t.count -= gone;
    rule_reach()->counts[cut ? 0 : 1 + gone]++;
    if (!load_text(&t, &r))
        return ((cut || gone) != mutant ? "a loss that no list names loads"
            : nullptr);
    want = cut ? "the losses of t:A pass 238 bytes of text" : want;
    if ((cut || gone) == mutant || strncmp(r.why, want, strlen(want)))
        return ("a load is refused for another reason than its losses");
    return (nullptr);
}

const char *seed_losses(uint64_t x, bool mutant)
{
    const char *fault = nullptr;

    for (int i = 0; !fault && i < RULE_TRIALS; i++)
        fault = losses_trial(&x, i, mutant);
    return (fault);
}

const char *seed_quotes(uint64_t x, bool mutant)
{
    const char *fault = nullptr;
    save_result_t r;
    uint32_t kind;
    text_t t;

    for (int i = 0; !fault && i < RULE_TRIALS; i++) {
        t = (text_t){};
        for (uint32_t n = 2 + (uint32_t)(rule_next(&x) % 4); n > 0; n--)
            put_name(&t, 4 + (uint32_t)(rule_next(&x) % 36), &x);
        kind = (uint32_t)(rule_next(&x) % RULE_REACH);
        if (!mutant)
            text_spoil(t.text, kind);
        rule_reach()->counts[kind]++;
        if (!load_text(&t, &r))
            fault = "a text of losses with a bad separator loads";
        else if (!strstr(r.why, "the losses of t:A do not read: "))
            fault = "a bad separator gives another reason";
    }
    return (fault);
}
