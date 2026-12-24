/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef SERVES_H
    #define SERVES_H

    #include "bridge_host_inspector_serve.h"
    #include "os.h"

constexpr uint32_t SERVES_SEEDS = 4096;
constexpr uint32_t SERVES_TRIALS = 64;
constexpr uint32_t SERVES_CLIENTS = 6;
constexpr uint32_t SERVES_ROUNDS = 20'000;
constexpr size_t SERVES_TEXT = 1024;

struct os_socket {
    char ask[SERVES_TEXT];
    char got[SERVES_TEXT];
    size_t len;
    size_t read;
    size_t written;
    bool ends;
    bool whole;
    bool taken;
    bool closed;
    bool answered;
    uint8_t pad[3];
};

typedef struct {
    uint64_t seeds[SERVES_SEEDS];
    uint64_t x;
    uint32_t seed_count;
    uint32_t reach[2];
    uint32_t clients;
    uint32_t answers;
    uint32_t pad1;
    os_socket_t listener;
    os_socket_t client[SERVES_CLIENTS];
    inspector_socket_t config;
    bool mutant;
    uint8_t pad[7];
} serves_t;

typedef struct {
    const char *name;
    const char *(*check)(void);
    const char *mutant;
    const char *reach[2];
} serves_rule_t;

os_socket_t *os_tcp_listen(const os_address_t *at, uint32_t backlog);

int os_socket_get_address(const os_socket_t *s, os_address_t *at);

int os_tcp_accept(os_socket_t *listener, os_socket_t **taken);

int64_t os_tcp_read(os_socket_t *s, void *room, size_t len);

int64_t os_tcp_write(os_socket_t *s, const void *bytes, size_t len);

void os_socket_close(os_socket_t *s);

serves_t *serves_get(void);

uint32_t serves_pick(uint32_t below);

void serves_say(os_socket_t *c, const char *format, ...);

void serves_draw_config(void);

bool serves_run(void);

bool serves_draw_host(os_socket_t *c);

const char *serves_check_hosts(void);

const char *serves_check_ends(void);

#endif
