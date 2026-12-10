/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef RPC_TEST_H
    #define RPC_TEST_H

    #include "bridge_host_inspector.h"

constexpr size_t RPC_TEXT_MOST = 8192;

inspector_source_t rpc_get_source(int *refuse, const char *kind);

void rpc_join(char *text, int count, char **words, int from);

int rpc_test_run(int count, char **words);

int http_test_run(int count, char **words);

#endif
