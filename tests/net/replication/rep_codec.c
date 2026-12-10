/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rep.h"

static int quantize(char **words)
{
    int64_t q = 0;
    double scale = strtod(words[3], nullptr);

    if (!strcmp(words[1], "dequantize")) {
        printf("value: %.17g\n", net_dequantize(strtoll(words[2], nullptr, 0),
            scale));
        return (0);
    }
    if (net_quantize(strtod(words[2], nullptr), scale, &q))
        printf("q: refused\n");
    else
        printf("q: %lld\n", (long long)q);
    return (0);
}

static int encode(int count, char **words)
{
    net_layout_t l = { REP_FIELDS, 7, sizeof(rep_state_t) };
    rep_state_t base = {};
    rep_state_t now = {};
    uint8_t out[REP_BYTES_MOST] = {};
    int64_t len = 0;

    for (int i = 2; i < count; i++) {
        if (!strncmp(words[i], "base.", 5))
            rep_set(&base, words[i] + 5);
        rep_set(&now, words[i] + 5 * !strncmp(words[i], "base.", 5));
    }
    len = net_delta_encode(&l, &base, &now, out);
    printf("encode: %lld\n", (long long)len);
    rep_print_hex(out, len);
    if (len > 0)
        len = net_delta_decode(&l, &base, out, (size_t)len);
    printf("decode: %lld\n", (long long)len);
    rep_print("state", &base);
    return (0);
}

static int decode(int count, char **words)
{
    net_layout_t l = { REP_FIELDS, 7, sizeof(rep_state_t) };
    rep_state_t state = {};
    uint8_t bytes[REP_BYTES_MOST] = {};
    size_t len = rep_hex(words[2], bytes);

    for (int i = 3; i < count; i++)
        rep_set(&state, words[i]);
    printf("decode: %lld\n", (long long)net_delta_decode(&l, &state, bytes,
        len));
    rep_print("state", &state);
    return (0);
}

static int wide(char **words)
{
    net_field_t fields[REP_WIDE] = {};
    net_layout_t l = { fields, REP_WIDE, REP_WIDE };
    uint8_t state[REP_WIDE] = {};
    uint8_t bytes[REP_BYTES_MOST] = {};
    size_t len = rep_hex(words[2], bytes);

    for (uint32_t i = 0; i < REP_WIDE; i++)
        fields[i] = (net_field_t){ .offset = i, .size = 1,
            .kind = NET_FIELD_BYTES };
    printf("decode: %lld\n", (long long)net_delta_decode(&l, state, bytes,
        len));
    printf("last: %u\n", state[REP_WIDE - 1]);
    return (0);
}

int rep_codec(int count, char **words)
{
    if (count == 4 && (!strcmp(words[1], "quantize")
        || !strcmp(words[1], "dequantize")))
        return (quantize(words));
    if (!strcmp(words[1], "delta"))
        return (encode(count, words));
    if (count >= 3 && !strcmp(words[1], "decode"))
        return (decode(count, words));
    if (count == 3 && !strcmp(words[1], "wide"))
        return (wide(words));
    return (rep_layout(count, words));
}
