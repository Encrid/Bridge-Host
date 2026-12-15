/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "fake.h"

static int64_t read_tick(void *ud)
{
    const fake_t *f = ud;

    return (f->fault == FAKE_TICK ? -1 : f->tick);
}

static int apply(void *ud, const void *at, uint64_t len)
{
    fake_t *f = ud;
    fake_image_t image = {};

    f->applies++;
    if (f->fault == FAKE_APPLY || (f->fault == FAKE_LATE && f->applies > 1)
        || len != sizeof(image))
        return (1);
    memcpy(&image, at, sizeof(image));
    f->state = image.state;
    f->tick = (int64_t)image.tick;
    return (0);
}

static int seed(void *ud, const void *at, uint64_t len)
{
    const fake_t *f = ud;

    return (f->fault == FAKE_SEED || !at || !len);
}

static int load(void *ud)
{
    const fake_t *f = ud;

    return (f->fault == FAKE_LOAD);
}

net_world_t fake_world(fake_t *f)
{
    net_world_t w = fake_calls();

    w.read_tick = read_tick;
    w.apply = apply;
    w.seed = f->fault == FAKE_NO_JOIN ? nullptr : seed;
    w.load = load;
    w.checksum = f->fault == FAKE_NO_CALL ? nullptr : w.checksum;
    w.ud = f;
    return (w);
}
