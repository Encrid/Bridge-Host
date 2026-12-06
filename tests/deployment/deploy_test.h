/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef BRIDGE_HOST_DEPLOY_TEST_H
    #define BRIDGE_HOST_DEPLOY_TEST_H

    #include "bridge_host_deployment.h"

void show_view(const deploy_t *d);

void show_artifact(const bridge_artifact_t *a, int load);

[[nodiscard]] int run_files(int count, char **words);

#endif
