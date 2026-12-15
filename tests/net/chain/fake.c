/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "fake.h"

static int64_t put_image(fake_t *f, uint64_t full, void *at, uint64_t len)
{
    const fake_image_t image = { full, (uint64_t)f->tick, f->state };

    if (f->fault == FAKE_SIZE || (f->fault == FAKE_TAKE && at))
        return (f->fault == FAKE_SIZE ? -1 : 1);
    if (at && len >= sizeof(image))
        memcpy(at, &image, sizeof(image));
    f->takes += at != nullptr;
    return (sizeof(image));
}

static int64_t take_image(void *ud, void *at, uint64_t len)
{
    return (put_image(ud, 1, at, len));
}

static int64_t take_delta(void *ud, uint32_t since, void *at, uint64_t len)
{
    fake_t *f = ud;

    f->since = since;
    return (put_image(f, 0, at, len));
}

static int checksum(void *ud, uint64_t *out)
{
    const fake_t *f = ud;

    *out = f->state;
    return (f->fault == FAKE_SUM ? -1 : 0);
}

net_world_t fake_calls(void)
{
    return ((net_world_t){ .take_image = take_image,
        .take_delta = take_delta, .checksum = checksum });
}
