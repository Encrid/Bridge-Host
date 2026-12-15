/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef TEST_NET_CHAIN_TEST_H
    #define TEST_NET_CHAIN_TEST_H

    #include "fake.h"

void chain_test_keep(net_chain_t *c, const fake_t *f, uint64_t step);

void chain_test_restore(net_chain_t *c, const fake_t *f, uint64_t step);

void chain_test_link(const net_chain_t *c, uint64_t step);

#endif
