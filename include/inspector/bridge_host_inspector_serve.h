/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef BRIDGE_HOST_INSPECTOR_SERVE_H
    #define BRIDGE_HOST_INSPECTOR_SERVE_H

    #include "bridge_host_inspector.h"

typedef struct {
    uint8_t address[4];
    uint16_t port;
    bool remote;
    uint8_t pad;
    uint32_t connections;
    uint32_t requests;
    uint32_t write;
} inspector_socket_t;

typedef struct inspector_server inspector_server_t;

[[nodiscard]] inspector_server_t *inspector_listen(inspector_t *in,
    const inspector_socket_t *s, char *why);

int inspector_serve(inspector_server_t *v);

uint16_t inspector_get_port(const inspector_server_t *v);

void inspector_stop(inspector_server_t *v);

#endif
