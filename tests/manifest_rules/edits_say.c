/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "edits.h"

static void add(said_t *s, const char *word)
{
    const size_t size = strlen(word) + 1;

    memcpy(s->text + s->len, word, size);
    s->len += size;
}

static void add_long(gen_t *g, said_t *s, const char *first, size_t len)
{
    char word[200] = "";

    gen_letters(g, word, len);
    memcpy(word, first, strlen(first));
    word[len - 1] = first[0] ? '@' : 'z';
    add(s, word);
}

static void say_first(gen_t *g, said_t *s)
{
    static const char *const FIRST[] = { "m:a@1", "m:a@", "ma@1", "m:a1",
        "m:a@1=", "", "@:", "m:a@2" };

    if (!gen_below(g, 8))
        add_long(g, s, "m:", 126 + gen_below(g, 4));
    else if (gen_below(g, 5))
        add(s, "m:ab@12");
    else
        add(s, FIRST[gen_below(g, 8)]);
}

static void say_one(gen_t *g, said_t *s)
{
    static const char *const WORDS[] = { "abi=1", "abi=0", "abi=4294967295",
        "abi=4294967296", "abi=-1", "abi=", "abi=12x", "abi=007", "abi=+1",
        "abi= 1", "abi", "pinned=true", "pinned=false", "pinned=yes",
        "pinned=", "reloadable=true", "reloadable=false", "reloadable=1",
        "config=g:C", "config=", "settings=a b", "settings=", "abix=1", "x",
        "scratch=5", "scratch=", "scratch=5=6", "", "=", "=1", "pinned",
        "config=a=b" };

    if (gen_below(g, 12))
        add(s, WORDS[gen_below(g, 32)]);
    else
        add_long(g, s, "", 59 + gen_below(g, 4));
}

void edits_say(gen_t *g, said_t *s)
{
    static const char *const GOOD[] = { "abi=3", "pinned=true",
        "reloadable=false", "config=g:C", "settings=a b", "scratch=9" };
    const bool good = gen_below(g, 3);

    *s = (said_t){};
    say_first(g, s);
    for (uint64_t i = 0; good && i < 6; i++)
        if (!i || gen_below(g, 2))
            add(s, GOOD[i]);
    for (uint64_t i = good ? !gen_below(g, 4) : gen_below(g, 6); i > 0; i--)
        say_one(g, s);
    if (!gen_below(g, 12))
        s->len--;
}
