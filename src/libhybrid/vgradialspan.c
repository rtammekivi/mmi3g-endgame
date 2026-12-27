#include "vgi.h"

typedef struct VGIVec {
    float x, y;
} VGIVec;

typedef union VGIFloatBits {
    float f;
    int i;
} VGIFloatBits;

typedef union VGIWide {
    long long q;
    struct {
        unsigned lo;
        int hi;
    } w;
} VGIWide;

typedef struct VGIRampCoord {
    float level;
    float t;
} VGIRampCoord;

typedef struct VGIRampOps {
    void *unk00[10];
    void (*fetch)(void *user, void *sampler, void *span);
} VGIRampOps;

typedef struct VGIRampPaint {
    char unk00[0x48];
    int mode;
} VGIRampPaint;

typedef struct VGIRampState {
    char unk000[0xcc];
    int sampler[5];
    void *coords;
    int count;
    char unk0e8[0x2d0 - 0xe8];
    VGIRampPaint *paint;
    char unk2d4[0x2fc - 0x2d4];
    VGIRampOps *ops;
    int unk300[2];
    void *user;
} VGIRampState;

extern unsigned hgFloatSqrt(unsigned x);
extern unsigned hgFloatRsqrt(unsigned x);
extern unsigned hgFixedToBits(int v, int e);
extern int hgBitsToFixed(unsigned x, int shift);
extern long long hgFloatToWide(unsigned x, int scale);
extern unsigned hgWideToFloat(long long v, int e);
extern double hgFabs(double x) __asm__("fabs");

#define vgiMulsWide(p, a, b) __asm__("dmuls.l %2,%3\n\tsts macl,%1\n\tsts mach,%0\n" : "=r"((p).w.hi), "=r"((p).w.lo) : "r"(a), "r"(b))

static __inline__ long long vgiWideMul(int a, int b)
{
    VGIWide p;

    vgiMulsWide(p, a, b);
    return p.q;
}

static __inline__ int vgiBits(float f)
{
    VGIFloatBits u;

    u.f = f;
    return u.i;
}

static __inline__ float vgiSqrt(float f)
{
    VGIFloatBits u;

    u.f = f;
    u.i = hgFloatSqrt(u.i);
    return u.f;
}

static __inline__ float vgiRsqrt(float f)
{
    VGIFloatBits u;

    u.f = f;
    u.i = hgFloatRsqrt(u.i);
    return u.f;
}

static __inline__ float vgiFixedToFloat(int v, int shift)
{
    VGIFloatBits u;

    u.i = hgFixedToBits(v, shift);
    return u.f;
}

static __inline__ int vgiFloatToFixed(float f, int shift)
{
    return hgBitsToFixed(vgiBits(f), shift);
}

static __inline__ long long vgiFloatToWide(float f, int shift)
{
    return hgFloatToWide(vgiBits(f), shift);
}

static __inline__ float vgiWideToFloat(long long v, int shift)
{
    VGIFloatBits u;

    u.i = hgWideToFloat(v, shift);
    return u.f;
}

static __inline__ int hgLessEqual(float a, float b)
{
    return a <= b;
}

static __inline__ float hgAbs(float a)
{
    return hgFabs(a);
}

static __inline__ float hgMax(float a, float b)
{
    return a > b ? a : b;
}

static __inline__ int vgiMax(int a, int b)
{
    if (b > a)
        a = b;
    return a;
}

static __inline__ int vgiExponent(float f)
{
    return vgiBits(f) & 0x7f800000;
}

static __inline__ float vgiDot(float ax, float ay, float bx, float by)
{
    return ax * bx + ay * by;
}

static __inline__ int vgiSame(float ax, float ay, float bx, float by)
{
    return ax == bx && ay == by;
}

int vgiRadialSpan(VGIRampState *st, VGIRampCoord *out, int x, int count, int y, const VGIVec *centerArg, const VGIVec *focusArg,
    const VGIColor16 *ramp, float radiusArg, const float *mArg)
{
    float ax, ay, bx, by, cx, cy;
    float ox, oy, fx, fy;
    float radius;
    const VGIVec *focus;
    register const VGIVec *center __asm__ ("r2");
    const float *m;

    center = centerArg;
    focus = focusArg;
    radius = radiusArg;
    m = mArg;
    if (hgLessEqual(radiusArg, 0.0f)) {
        const VGIColor16 *color = ramp;
        int i;

        if (st->paint->mode != 0x1c01)
            color += 255;
        for (i = 0; i < count; i++)
            ((VGIColor16 *)out)[i] = *color;
        return 1;
    }
    ax = m[0];
    bx = m[1];
    cx = m[2];
    ay = m[3];
    by = m[4];
    cy = m[5];
    ox = center->x;
    oy = center->y;
    fx = focus->x;
    fy = focus->y;
    if (vgiSame(ox, oy, fx, fy)) {
        float u, v, du, dv;
        float qa, qb, qc;
        int i;
        long long dda, da, a;
        int iu, iv, idu, idv;
        int k, s;
        float last = count - 1;
        float inv = 1.0f / radius;
        float sx, sy, px, py;
        float e0, e1;

        ax *= inv;
        bx *= inv;
        cx *= inv;
        ay *= inv;
        by *= inv;
        cy *= inv;
        ox *= inv;
        oy *= inv;
        sx = vgiFixedToFloat(x * 2 + 1, -1);
        sy = vgiFixedToFloat(y * 2 + 1, -1);
        px = ax * sx + bx * sy + cx - ox;
        py = ay * sx + by * sy + cy - oy;
        qa = vgiDot(ax, ay, ax, ay);
        qb = vgiDot(ax, ay, px, py);
        qc = vgiDot(px, py, px, py);
        u = qb;
        v = vgiDot(px, py, bx, by);
        du = qa;
        dv = vgiDot(ax, ay, bx, by);
        qb = qb + qb;
        e0 = hgAbs(qc);
        e1 = hgAbs((du * last + qb) * last + qc);
        s = (unsigned)vgiBits(hgMax(e1, e0)) >> 23;
        s = 188 - s;
        dda = vgiFloatToWide(qa, s);
        da = vgiFloatToWide(qb, s);
        a = vgiFloatToWide(qc, s);
        da += dda;
        dda += dda;
        {
            k = vgiMax(vgiMax(vgiMax(vgiExponent(u), vgiExponent(du * last + u)), vgiExponent(v)), vgiExponent(dv * last + v));
            k >>= 23;
            k = 157 - k;
        }
        iu = vgiFloatToFixed(u, k);
        iv = vgiFloatToFixed(v, k);
        idu = vgiFloatToFixed(du, k);
        idv = vgiFloatToFixed(dv, k);
        i = 0;
        if (i < count) {
            int ns;

            ns = -s;
            do {
                float g = hgMax(vgiWideToFloat(a, ns), 1.17549435e-38f);
                float r = vgiRsqrt(g);

                float level = vgiWideToFloat(vgiWideMul(iu, iu) + vgiWideMul(iv, iv), -k * 2) * r;

                    out[i].level = level;
                    out[i].t = g * r;
                iu += idu;
                iv += idv;
                    a += da;
                da += dda;
                i++;
            } while (i < count);
        }
    } else {
        register float nx __asm__ ("fr15");
        register float rad __asm__ ("fr12");
        float limit, len, inv;
        float rr;
        register float ff __asm__ ("fr13");
        float gx, gy;
        float qa, qm;
        float xx, xy, yy, x0, x2, x1, y1, c1, x3, x4;
        float uu, vu, uv, vv, u0;
        float sy;
        register float px __asm__ ("fr3");
        register float py __asm__ ("fr2");
        register float sx __asm__ ("fr14");
        float e0, e1;
        float u, qc, qb;
        int i;
        long long dda, a;
        register long long da __asm__ ("r9");
        int s;
        int iu, iv, idu, idv, idg;
        register int ig __asm__ ("r11");
        int k, kg;
        float last;
        register float g0 __asm__ ("fr13");
        float fxx, fyy;
        register float fxy __asm__ ("fr5");
        float axx, axb, ayy, ayb;
        int bias;

        fx -= ox;
        fy -= oy;
        len = vgiSqrt(fx * fx + fy * fy);
        limit = radius * 0.9921875f;
        if (len > limit) {
            float t = limit / len;

            fx *= t;
            fy *= t;
        }
        ff = fx * fx + fy * fy;
        rad = radius * radius;
        inv = 1.0f / (rad - ff);
        nx = fx * inv;
        fy *= inv;
        ff *= inv;
        rad *= inv;
        rr = rad * inv;
        {
            float p = ax * nx;

            gx = p + fy * ay;
        }
        {
            float p = bx * nx;

            gy = p + fy * by;
        }
        fxx = nx * nx;
        fyy = fy * fy;
        fxy = fy * nx;
        xx = rr - fyy;
        xy = fxy + fxy;
        yy = rr - fxx;
        x0 = rad * nx;
        x2 = x0 + x0;
        x1 = -x2;
        x3 = 2.0f * (rad * fy);
        y1 = -x3;
        c1 = rad * ff;
        uu = ay * fxy;
        uu += ax * xx;
        vu = by * fxy;
        vu += bx * xx;
        uv = ax * fxy;
        uv += ay * yy;
        vv = bx * fxy;
        vv += by * yy;
        x4 = (ax * nx + ay * fy) * rad;
        u0 = -x4;
        rad *= bx * nx + by * fy;
        rad = -rad;
        axx = ax * ax;
        axb = ax * bx;
        ayy = ay * ay;
        ayb = ay * by;
        {
            float p = axx + ayy;
            float d = axx * fyy;

            p *= rr;
            p -= d;
            p += 2.0f * (ax * ay) * fxy;
            p -= ayy * fxx;
            qa = p;
        }
        {
            float s = axb + ayb;
            float d = axb * fyy;
            float p = rr * s - d + (bx * ay + ax * by) * fxy - ayb * fxx;

            qm = p;
        }
        sx = vgiFixedToFloat(x * 2 + 1, -1);
        sy = vgiFixedToFloat(y * 2 + 1, -1);
        px = ax * sx + bx * sy + cx - ox;
        py = ay * sx + by * sy + cy - oy;
        {
            float p = px * uu + py * uv + u0;

            u = p;
        }
        {
            float a0 = px * px;
            float a1 = px * py;
            float a2, a3;

            a0 *= xx;
            a1 *= xy;
            a0 += a1;
            a2 = py * py;
            a2 *= yy;
            a3 = x1 * px;
            a2 += a3;
            a0 += a2;
            a2 = y1 * py;
            a2 += c1;
            qc = a0 + a2;
        }
        if (hgLessEqual(0.0f, x0 * x2))
            bias = 188;
        g0 = px * nx + py * fy - ff;
        qb = u + u;
        rad += px * vu + py * vv;
        last = count - 1;
        e0 = hgAbs(qc);
        e1 = hgAbs((qa * last + qb) * last + qc);
        s = (unsigned)vgiBits(hgMax(e1, e0)) >> 23;
        s = bias - s;
        dda = vgiFloatToWide(qa, s);
        da = vgiFloatToWide(qb, s);
        a = vgiFloatToWide(qc, s);
        da += dda;
        dda += dda;
        {
            int p = vgiMax(vgiMax(vgiMax(vgiExponent(u), vgiExponent(qa * last + u)), vgiExponent(rad)), vgiExponent(qm * last + rad));

            k = p;
            k >>= 23;
            k = 157 - k;
        }
        iu = vgiFloatToFixed(u, k);
        idu = vgiFloatToFixed(qa, k);
        iv = vgiFloatToFixed(rad, k);
        idv = vgiFloatToFixed(qm, k);
        {
            int p = vgiMax(vgiExponent(g0), vgiExponent(gx * last + g0));

            kg = p;
            kg >>= 23;
            kg = 157 - kg;
        }
        ig = vgiFloatToFixed(g0, kg);
        idg = vgiFloatToFixed(gx, kg);
        i = 0;
        if (i < count) {
            int ns;
            int nkg;

            ns = -s;
            k = -k;
            nkg = -kg;
            do {
                float g = vgiWideToFloat(a, ns);
                float r = vgiRsqrt(g);
                float dx = vgiFixedToFloat(iu, k) * r + gx;
                float dy = vgiFixedToFloat(iv, k) * r + gy;

                dx *= dx;
                dy *= dy;
                dx += dy;
                out[i].level = dx;
                {
                float *d = &out[i].t;
                float p = vgiFixedToFloat(ig, nkg);

                    r *= g;
                    r += p;
                    *d = r;
                }
                    a += da;
                da += dda;
                ig += idg;
                iu += idu;
                iv += idv;
                i++;
            } while (i < count);
        }
    }
    st->coords = out;
    st->count = count;
    st->ops->fetch(st->user, st->sampler, &st->coords);
    return 0;
}
