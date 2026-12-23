/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <float.h>
#include <math.h>
#include <string.h>

#include "replication.h"

#if defined(BH_TEST_CUT_FITS) && !defined(BH_TEST_BUILD)
    #error BH_TEST_CUT_FITS is for the test build of Bridge-Host only
#endif
#ifdef BH_TEST_CUT_FITS
constexpr bool CUT_FITS = true;
#else
constexpr bool CUT_FITS = false;
#endif

bool field_code(const net_field_t *f, const uint8_t *state, uint64_t *code)
{
    float small = 0.0F;
    double value = 0.0;
    int64_t q = 0;

    *code = 0;
    if (f->kind == NET_FIELD_INT) {
        memcpy(code, state + f->offset, f->size);
        return (true);
    }
    if (f->size == 4) {
        memcpy(&small, state + f->offset, sizeof(small));
        value = small;
    } else
        memcpy(&value, state + f->offset, sizeof(value));
    if (net_quantize(value, f->scale, &q))
        return (false);
    *code = (uint64_t)q;
    return (true);
}

uint64_t field_wrap(const net_field_t *f, uint64_t delta)
{
    uint32_t shift = f->kind == NET_FIELD_FLOAT ? 0 : 64 - 8 * f->size;

    return ((uint64_t)((int64_t)(delta << shift) >> shift));
}

bool field_fits(const net_field_t *f, uint64_t code)
{
    double value = net_dequantize((int64_t)code, f->scale);

    return (CUT_FITS || f->kind == NET_FIELD_INT || f->size == 8
        || fabs(value) <= FLT_MAX);
}

void field_store(const net_field_t *f, uint8_t *state, uint64_t code)
{
    double value = 0.0;
    float small = 0.0F;

    if (f->kind == NET_FIELD_INT) {
        memcpy(state + f->offset, &code, f->size);
        return;
    }
    value = net_dequantize((int64_t)code, f->scale);
    small = (float)value;
    if (f->size == 4)
        memcpy(state + f->offset, &small, sizeof(small));
    else
        memcpy(state + f->offset, &value, sizeof(value));
}
