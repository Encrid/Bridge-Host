/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef SERVE_H
    #define SERVE_H

    #include "bridge_host_inspector_serve.h"
    #include "os.h"
    #include "rpc.h"

constexpr size_t SERVE_HEAD_ROOM = 160;
constexpr uint32_t SERVE_BACKLOG = 64;

typedef struct {
    os_socket_t *s;
    char *in;
    char *out;
    size_t got;
    size_t sent;
    size_t out_len;
} serve_slot_t;

struct inspector_server {
    inspector_t *in;
    os_socket_t *listener;
    serve_slot_t *slots;
    char *rooms;
    size_t in_most;
    size_t out_most;
    uint32_t connections;
    uint32_t requests;
    uint32_t write;
    uint16_t port;
    uint8_t address[4];
};

void serve_close_slot(serve_slot_t *slot);

bool serve_goes_on(bool open, bool whole);

uint32_t serve_slot(inspector_server_t *v, serve_slot_t *slot, bool answer);

#endif
