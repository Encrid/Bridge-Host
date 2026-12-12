/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef SERVE_TEST_H
    #define SERVE_TEST_H

    #include "bridge_host_inspector_serve.h"
    #include "os.h"

constexpr uint64_t SERVE_SETTLE = 100'000'000;
constexpr uint64_t SERVE_STEP = 10'000'000;
constexpr uint32_t SERVE_TRIES = 200;
constexpr uint32_t SERVE_CLIENTS = 2;
constexpr int SERVE_BIG = 30'000;
constexpr size_t SERVE_ROOM = 16 << 20;
constexpr size_t SERVE_LARGE = 1 << 20;
constexpr uint32_t SERVE_WRITE = 65'536;
constexpr size_t SERVE_ANSWER = 1 << 16;
constexpr size_t SERVE_ASK = 160;
constexpr uint32_t SERVE_REACH = 40;
constexpr uint64_t SERVE_REACH_NANOS = 500'000'000;

typedef struct {
    uint32_t connections;
    uint32_t requests;
    uint32_t bytes;
    int rows;
    uint32_t write;
} serve_plan_t;

typedef struct {
    inspector_t *in;
    inspector_server_t *v;
    os_socket_t *c[SERVE_CLIENTS];
    int rows;
    uint32_t pad;
} serve_test_t;

inspector_source_t serve_get_source(int *rows);

bool serve_open(serve_test_t *t, const serve_plan_t *p);

void serve_close(serve_test_t *t);

bool serve_send(serve_test_t *t, uint32_t client, const char *text);

void serve_pause(uint64_t nanos);

void serve_once(serve_test_t *t);

void serve_flood(serve_test_t *t);

void serve_receive(serve_test_t *t, uint32_t client, bool whole);

int serve_listen(char **words);

int serve_ask(const char *kind);

int serve_post(char **words, int count);

#endif
