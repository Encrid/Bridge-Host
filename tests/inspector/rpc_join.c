/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rpc_test.h"

static const char *get_word(const char *word)
{
    if (!strcmp(word, "<tab>"))
        return ("\t");
    if (!strcmp(word, "<sp>"))
        return (" ");
    return (word);
}

void rpc_join(char *text, int count, char **words, int from)
{
    bool joined = true;
    bool cut = false;

    text[0] = '\0';
    for (int i = from; i < count; i++) {
        cut = !strcmp(words[i], "<crlf>");
        if (!joined && !cut)
            strcat(text, " ");
        strcat(text, cut ? "\r\n" : get_word(words[i]));
        joined = cut;
    }
}
