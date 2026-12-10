/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rep.h"

static void rep_set_more(rep_state_t *s, const char *word)
{
    if (word[0] == 'e')
        s->e = strtof(word + 2, nullptr);
    else if (word[0] == 'f')
        s->f = strtod(word + 2, nullptr);
    else if (word[0] == 'n')
        strncpy(s->n, word + 2, sizeof(s->n));
}

void rep_set(rep_state_t *s, const char *word)
{
    const char *value = word + 2;

    switch (word[0]) {
        case 'a':
            s->a = (int8_t)strtoll(value, nullptr, 0);
            break;
        case 'b':
            s->b = (int16_t)strtoll(value, nullptr, 0);
            break;
        case 'c':
            s->c = (int32_t)strtoll(value, nullptr, 0);
            break;
        case 'd':
            s->d = strtoll(value, nullptr, 0);
            break;
        default:
            rep_set_more(s, word);
    }
}

void rep_print(const char *what, const rep_state_t *s)
{
    printf("%s: a %d b %d c %d d %lld e %.9g f %.17g n '%.8s'\n", what, s->a,
        s->b, s->c, (long long)s->d, (double)s->e, s->f, s->n);
}

size_t rep_hex(const char *word, uint8_t *out)
{
    size_t len = strlen(word) / 2;
    char pair[3] = "";

    if (len > REP_BYTES_MOST)
        len = REP_BYTES_MOST;
    for (size_t i = 0; i < len; i++) {
        memcpy(pair, word + 2 * i, 2);
        out[i] = (uint8_t)strtoul(pair, nullptr, 16);
    }
    return (len);
}

void rep_print_hex(const uint8_t *bytes, int64_t len)
{
    printf("bytes:");
    for (int64_t i = 0; i < len; i++)
        printf(" %02x", bytes[i]);
    printf("\n");
}
