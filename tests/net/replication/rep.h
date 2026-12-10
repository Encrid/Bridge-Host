/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef REP_H
    #define REP_H

    #include <stddef.h>

    #include "bridge_host_net_replication.h"

constexpr uint32_t REP_BYTES_MOST = 1024;
constexpr uint32_t REP_WIDE = 64;

typedef struct {
    int8_t a;
    uint8_t pad0;
    int16_t b;
    int32_t c;
    int64_t d;
    float e;
    uint8_t pad1[4];
    double f;
    char n[8];
} rep_state_t;

constexpr net_field_t REP_FIELDS[7] = {
    { .offset = offsetof(rep_state_t, a), .size = 1, .kind = NET_FIELD_INT },
    { .offset = offsetof(rep_state_t, b), .size = 2, .kind = NET_FIELD_INT },
    { .offset = offsetof(rep_state_t, c), .size = 4, .kind = NET_FIELD_INT },
    { .offset = offsetof(rep_state_t, d), .size = 8, .kind = NET_FIELD_INT },
    { .scale = 100.0, .offset = offsetof(rep_state_t, e), .size = 4,
        .kind = NET_FIELD_FLOAT },
    { .scale = 1000.0, .offset = offsetof(rep_state_t, f), .size = 8,
        .kind = NET_FIELD_FLOAT },
    { .offset = offsetof(rep_state_t, n), .size = 8, .kind = NET_FIELD_BYTES },
};

void rep_set(rep_state_t *s, const char *word);

void rep_print(const char *what, const rep_state_t *s);

size_t rep_hex(const char *word, uint8_t *out);

void rep_print_hex(const uint8_t *bytes, int64_t len);

int rep_codec(int count, char **words);

int rep_layout(int count, char **words);

int rep_schedule(int count, char **words);

#endif
