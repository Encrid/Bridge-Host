/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#include "rules_image.h"

static void say_word(said_t *s, const char *w)
{
    size_t n = strlen(w);

    memcpy(s->text + s->len, w, n + 1);
    s->len += n + 1;
}

static void say_identity(gen_t *g, said_t *s, int fault)
{
    size_t name = 128;
    bool cut = false;

    if (fault != 6)
        name = 4 + gen_below(g, 124);
    cut = gen_below(g, 2);
    *s = (said_t){ .abi = 1 + (int64_t)gen_below(g, UINT32_MAX) };
    if ((cut || !g->index) && fault != 6)
        name = 127;
    gen_letters(g, s->identity, name);
    s->colon_at = 1;
    s->identity[1] = ':';
    s->identity[name - 2] = '@';
    say_word(s, s->identity);
}

static void say_abi(said_t *s)
{
    char w[200];

    snprintf(w, sizeof(w), "abi=%" PRId64, s->abi);
    s->abi_at = s->len;
    say_word(s, w);
}

static void say_text(gen_t *g, said_t *s, char *value, const char *key)
{
    char w[200];

    if (!gen_below(g, 2))
        return;
    gen_letters(g, value, 1 + gen_below(g, 20));
    snprintf(w, sizeof(w), "%s=%s", key, value);
    say_word(s, w);
}

void say(gen_t *g, said_t *s, int fault)
{
    const char *pin = nullptr;

    say_identity(g, s, fault);
    if (fault >= 9 && fault <= 11)
        s->abi = (int64_t[]){ (int64_t)UINT32_MAX + 1, -1, 0 }[fault - 9];
    if (gen_below(g, 2) && fault != 9 && fault != 10)
        say_abi(s);
    say_text(g, s, s->config, "config");
    say_text(g, s, s->settings, "settings");
    s->pinned = gen_below(g, 2);
    s->reloadable = gen_below(g, 2);
    pin = s->pinned ? "pinned=true" : "pinned=false";
    say_word(s, fault == 8 ? "pinned=yes" : pin);
    if (fault == 7)
        say_word(s, "pinned=true");
    say_word(s, s->reloadable ? "reloadable=true" : "reloadable=false");
    if (!s->abi_at)
        say_abi(s);
}
