/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rep.h"

static enum net_field_kind get_kind(char letter)
{
    letter = (char)tolower((unsigned char)letter);
    if (letter == 'i')
        return (NET_FIELD_INT);
    if (letter == 'f')
        return (NET_FIELD_FLOAT);
    return (letter == 'b' ? NET_FIELD_BYTES : 9);
}

static void take_field(net_field_t *f, char *word)
{
    char *end = word + 1;

    f->kind = get_kind(word[0]);
    f->blend = isupper((unsigned char)word[0]) ? 1 : 0;
    f->offset = (uint32_t)strtoul(end + 1, &end, 10);
    f->size = (uint32_t)strtoul(end + 1, &end, 10);
    if (*end == ':')
        f->scale = strtod(end + 1, &end);
    if (*end == ':')
        f->blend = (uint8_t)strtoul(end + 1, nullptr, 10);
}

static int tiny(char **words)
{
    net_field_t field = { .scale = 1e-30, .size = 4, .kind = NET_FIELD_FLOAT };
    net_layout_t l = { &field, 1, sizeof(float) };
    float state = 0.0F;
    uint8_t bytes[REP_BYTES_MOST] = {};
    size_t len = rep_hex(words[2], bytes);

    printf("decode: %lld\n", (long long)net_delta_decode(&l, &state, bytes,
        len));
    printf("value: %.9g\n", (double)state);
    return (0);
}

int rep_layout(int count, char **words)
{
    net_field_t fields[NET_FIELDS_MOST + 1] = {};
    net_layout_t l = { fields, 0, 0 };
    char why[NET_WHY_MOST] = "";

    if (count == 3 && !strcmp(words[1], "tiny"))
        return (tiny(words));
    if (count < 3 || strcmp(words[1], "layout"))
        return (rep_schedule(count, words));
    l.size = (uint32_t)strtoul(words[2], nullptr, 10);
    for (int i = 3; i < count; i++)
        take_field(&fields[l.count++], words[i]);
    if (count == 4 && !strcmp(words[3], "many"))
        l.count = NET_FIELDS_MOST + 1;
    if (net_layout_check(&l, why))
        printf("layout: %s\n", why);
    else
        printf("layout: taken, most %zu\n", net_delta_most(&l));
    return (0);
}
