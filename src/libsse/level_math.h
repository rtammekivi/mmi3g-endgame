#ifndef LEVEL_MATH_H
#define LEVEL_MATH_H

typedef union {
    float f;
    struct {
        unsigned short lo;
        unsigned short hi;
    } s;
} FloatBits;

static __inline__ float level_log_inline(const float x)
{
    FloatBits u;
    short n;
    float y = -3000.0f;

    if (x == 1.0f)
        y = 0.0f;
    else if (x > 0.001f) {
        u.f = x;
        n = (short)(((u.s.hi & 0x7f80) >> 7) - 126);
        u.s.hi = (u.s.hi & 0x807f) | 0x3f00;
        y = (float)n * 301.03f - 808.53564f + (1228.801f - 422.2186f * u.f) * u.f;
    }
    return y;
}

static __inline__ float level_exp_inline(const float x)
{
    FloatBits u;
    short n;

    if (x == 0.0f)
        u.f = 1.0f;
    else {
        u.f = x * 0.0016609641f;
        n = (short)u.f;
        if (u.f < 0.0f)
            n = n - 1;
        u.f -= n;
        u.f = (0.34270835f * u.f + 0.6520217f) * u.f + 1.0023915f;
        u.s.hi = (u.s.hi & 0x407f) | ((n + 127) << 7);
    }
    return u.f;
}

static __inline__ float level_ratio_inline(const float x)
{
    FloatBits u;
    short n;
    float r = 1.0f;

    if (x != 0.0f) {
        u.f = x * 0.1660964f;
        n = (short)u.f;
        if (u.f < 0.0f)
            n = n - 1;
        u.f -= n;
        u.f = (0.34270835f * u.f + 0.6520217f) * u.f + 1.0023915f;
        u.s.hi = (u.s.hi & 0x407f) | ((n + 127) << 7);
        r = u.f;
    }
    return r;
}

#endif
