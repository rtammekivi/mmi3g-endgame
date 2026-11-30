/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
__asm__(".set _ZTV19CNvH264decTransform, 0x082c23a0 - 8");
__asm__(".global FUN_08285280\n.set FUN_08285280, _Z24CreateNvH264decTransformv");

extern const unsigned char nv_dq4[6][16] __asm__("d_082c23c8");
extern const unsigned char nv_frame8[128] __asm__("d_082c2428");
extern const unsigned char nv_field8[128] __asm__("d_082c24a8");
extern const unsigned char nv_dq8[6][64] __asm__("d_082c2528");
extern const int nv_dc_luma[6] __asm__("d_082c26a8");
extern const int nv_dc_chroma[6] __asm__("d_082c26c0");

struct INvH264decTransform {
    virtual void Scan4x4(const short *s, short *d, int field) = 0;
    virtual void Dequant4x4(short *c, int qp, const unsigned char *w) = 0;
    virtual void Idct4x4(short *b) = 0;
    virtual void Scan8x8(const short *s, short *d, int field) = 0;
    virtual void Dequant8x8(short *c, int qp, const unsigned char *w) = 0;
    virtual void Idct8x8(short *b) = 0;
    virtual void DequantLumaDC(short *c, int qp, unsigned char w) = 0;
    virtual void HadamardLumaDC(short *b) = 0;
    virtual void DequantChromaDC(short *c, int qp, unsigned char w) = 0;
    virtual void HadamardChromaDC(short *b) = 0;
};

struct CNvH264decTransform : INvH264decTransform {
    virtual void key();
    void Scan4x4(const short *s, short *d, int field);
    void Dequant4x4(short *c, int qp, const unsigned char *w);
    void Idct4x4(short *b);
    void Scan8x8(const short *s, short *d, int field);
    void Dequant8x8(short *c, int qp, const unsigned char *w);
    void Idct8x8(short *b);
    void DequantLumaDC(short *c, int qp, unsigned char w);
    void HadamardLumaDC(short *b);
    void DequantChromaDC(short *c, int qp, unsigned char w);
    void HadamardChromaDC(short *b);
    void ReconLuma4x4(const unsigned char *p, const short *r, unsigned char *d, int stride);
    void CopyLuma4x4(const unsigned char *p, unsigned char *d, int stride);
    void ReconChroma4x4(const unsigned char *p, const short *r, unsigned char *d, int stride);
    void CopyChroma4x4(const unsigned char *p, unsigned char *d, int stride);
};

static inline int clip(int v, int max)
{
    int t = 0;
    if (v >= 0) {
        t = v;
        if (v > max)
            t = max;
    }
    return t;
}

INvH264decTransform *CreateNvH264decTransform()
{
    return new CNvH264decTransform;
}

void CNvH264decTransform::Scan4x4(const short *s, short *d, int field)
{
    if (!field) {
        d[0] = s[0];
        d[1] = s[1];
        d[4] = s[2];
        d[8] = s[3];
        d[5] = s[4];
        d[2] = s[5];
        d[3] = s[6];
        d[6] = s[7];
        d[9] = s[8];
        d[12] = s[9];
        d[13] = s[10];
        d[10] = s[11];
        d[7] = s[12];
        d[11] = s[13];
        d[14] = s[14];
        d[15] = s[15];
    } else {
        d[0] = s[0];
        d[4] = s[1];
        d[1] = s[2];
        d[8] = s[3];
        d[12] = s[4];
        d[5] = s[5];
        d[9] = s[6];
        d[13] = s[7];
        d[2] = s[8];
        d[6] = s[9];
        d[10] = s[10];
        d[14] = s[11];
        d[3] = s[12];
        d[7] = s[13];
        d[11] = s[14];
        d[15] = s[15];
    }
}

void CNvH264decTransform::Dequant4x4(short *c, int qp, const unsigned char *w)
{
    int per = qp / 6;
    int rem = qp % 6;
    const unsigned char *t = nv_dq4[rem];
    unsigned char i;
    if (qp > 23) {
        int sh = per - 4;
        for (i = 0; i < 16; i++)
            c[i] = (c[i] * w[i] * t[i]) << sh;
    } else {
        int sh = 4 - per;
        int rnd = 1 << (sh - 1);
        for (i = 0; i < 16; i++)
            c[i] = (c[i] * w[i] * t[i] + rnd) >> sh;
    }
}

void CNvH264decTransform::Idct4x4(short *b)
{
    int i;
    short a0, a1, a2, a3;
    for (i = 0; i < 4; i++) {
        a0 = b[0] + b[2];
        a1 = b[0] - b[2];
        a2 = (b[1] >> 1) - b[3];
        a3 = b[1] + (b[3] >> 1);
        b[0] = a0 + a3;
        b[1] = a1 + a2;
        b[2] = a1 - a2;
        b[3] = a0 - a3;
        b += 4;
    }
    b -= 16;
    a0 = b[0] + b[8];
    a1 = b[0] - b[8];
    a2 = (b[4] >> 1) - b[12];
    a3 = b[4] + (b[12] >> 1);
    b[0] = (a0 + a3 + 32) >> 6;
    b[4] = (a1 + a2 + 32) >> 6;
    b[8] = (a1 - a2 + 32) >> 6;
    b[12] = (a0 - a3 + 32) >> 6;
    a0 = b[1] + b[9];
    a1 = b[1] - b[9];
    a2 = (b[5] >> 1) - b[13];
    a3 = b[5] + (b[13] >> 1);
    b[1] = (a0 + a3 + 32) >> 6;
    b[5] = (a1 + a2 + 32) >> 6;
    b[9] = (a1 - a2 + 32) >> 6;
    b[13] = (a0 - a3 + 32) >> 6;
    a0 = b[2] + b[10];
    a1 = b[2] - b[10];
    a2 = (b[6] >> 1) - b[14];
    a3 = b[6] + (b[14] >> 1);
    b[2] = (a0 + a3 + 32) >> 6;
    b[6] = (a1 + a2 + 32) >> 6;
    b[10] = (a1 - a2 + 32) >> 6;
    b[14] = (a0 - a3 + 32) >> 6;
    a0 = b[3] + b[11];
    a1 = b[3] - b[11];
    a2 = (b[7] >> 1) - b[15];
    a3 = b[7] + (b[15] >> 1);
    b[3] = (a0 + a3 + 32) >> 6;
    b[7] = (a1 + a2 + 32) >> 6;
    b[11] = (a1 - a2 + 32) >> 6;
    b[15] = (a0 - a3 + 32) >> 6;
}

void CNvH264decTransform::Scan8x8(const short *s, short *d, int field)
{
    const unsigned char *t = field ? nv_field8 : nv_frame8;
    int i;
    for (i = 0; i < 128; i += 2)
        d[t[i] * 8 + t[i + 1]] = *s++;
}

void CNvH264decTransform::Dequant8x8(short *c, int qp, const unsigned char *w)
{
    int per = qp / 6;
    int rem = qp % 6;
    const unsigned char *t = nv_dq8[rem];
    int i;
    if (qp > 35) {
        int sh = per - 6;
        for (i = 0; i < 64; i++)
            c[i] = (c[i] * w[i] * t[i]) << sh;
    } else {
        int sh = 6 - per;
        int rnd = 1 << (sh - 1);
        for (i = 0; i < 64; i++)
            c[i] = (c[i] * w[i] * t[i] + rnd) >> sh;
    }
}

void CNvH264decTransform::Idct8x8(short *b)
{
    short m1[64], m2[64], m3[64], m4[64], m5[64], m6[64];
    short *p = m1;
    int i, j;
    for (i = 0; i < 8; i++) {
        *p++ = b[0] + b[4];
        *p++ = b[5] - b[3] - b[7] - (b[7] >> 1);
        *p++ = b[0] - b[4];
        *p++ = b[1] + b[7] - b[3] - (b[3] >> 1);
        *p++ = (b[2] >> 1) - b[6];
        *p++ = b[7] - b[1] + b[5] + (b[5] >> 1);
        *p++ = b[2] + (b[6] >> 1);
        *p++ = b[3] + b[5] + b[1] + (b[1] >> 1);
        b += 8;
    }
    for (i = 0; i < 8; i++) {
        m2[i * 8 + 0] = m1[i * 8 + 0] + m1[i * 8 + 6];
        m2[i * 8 + 1] = m1[i * 8 + 1] + (m1[i * 8 + 7] >> 2);
        m2[i * 8 + 2] = m1[i * 8 + 2] + m1[i * 8 + 4];
        m2[i * 8 + 3] = m1[i * 8 + 3] + (m1[i * 8 + 5] >> 2);
        m2[i * 8 + 4] = m1[i * 8 + 2] - m1[i * 8 + 4];
        m2[i * 8 + 5] = (m1[i * 8 + 3] >> 2) - m1[i * 8 + 5];
        m2[i * 8 + 6] = m1[i * 8 + 0] - m1[i * 8 + 6];
        m2[i * 8 + 7] = m1[i * 8 + 7] - (m1[i * 8 + 1] >> 2);
    }
    for (i = 0; i < 8; i++) {
        m3[i * 8 + 0] = m2[i * 8 + 0] + m2[i * 8 + 7];
        m3[i * 8 + 1] = m2[i * 8 + 2] + m2[i * 8 + 5];
        m3[i * 8 + 2] = m2[i * 8 + 4] + m2[i * 8 + 3];
        m3[i * 8 + 3] = m2[i * 8 + 6] + m2[i * 8 + 1];
        m3[i * 8 + 4] = m2[i * 8 + 6] - m2[i * 8 + 1];
        m3[i * 8 + 5] = m2[i * 8 + 4] - m2[i * 8 + 3];
        m3[i * 8 + 6] = m2[i * 8 + 2] - m2[i * 8 + 5];
        m3[i * 8 + 7] = m2[i * 8 + 0] - m2[i * 8 + 7];
    }
    for (j = 0; j < 8; j++) {
        m4[0 * 8 + j] = m3[0 * 8 + j] + m3[4 * 8 + j];
        m4[1 * 8 + j] = m3[5 * 8 + j] - m3[3 * 8 + j] - m3[7 * 8 + j] - (m3[7 * 8 + j] >> 1);
        m4[2 * 8 + j] = m3[0 * 8 + j] - m3[4 * 8 + j];
        m4[3 * 8 + j] = m3[1 * 8 + j] + m3[7 * 8 + j] - m3[3 * 8 + j] - (m3[3 * 8 + j] >> 1);
        m4[4 * 8 + j] = (m3[2 * 8 + j] >> 1) - m3[6 * 8 + j];
        m4[5 * 8 + j] = m3[7 * 8 + j] - m3[1 * 8 + j] + m3[5 * 8 + j] + (m3[5 * 8 + j] >> 1);
        m4[6 * 8 + j] = m3[2 * 8 + j] + (m3[6 * 8 + j] >> 1);
        m4[7 * 8 + j] = m3[3 * 8 + j] + m3[5 * 8 + j] + m3[1 * 8 + j] + (m3[1 * 8 + j] >> 1);
    }
    for (j = 0; j < 8; j++) {
        m5[0 * 8 + j] = m4[0 * 8 + j] + m4[6 * 8 + j];
        m5[1 * 8 + j] = m4[1 * 8 + j] + (m4[7 * 8 + j] >> 2);
        m5[2 * 8 + j] = m4[2 * 8 + j] + m4[4 * 8 + j];
        m5[3 * 8 + j] = m4[3 * 8 + j] + (m4[5 * 8 + j] >> 2);
        m5[4 * 8 + j] = m4[2 * 8 + j] - m4[4 * 8 + j];
        m5[5 * 8 + j] = (m4[3 * 8 + j] >> 2) - m4[5 * 8 + j];
        m5[6 * 8 + j] = m4[0 * 8 + j] - m4[6 * 8 + j];
        m5[7 * 8 + j] = m4[7 * 8 + j] - (m4[1 * 8 + j] >> 2);
    }
    for (j = 0; j < 8; j++) {
        m6[0 * 8 + j] = m5[0 * 8 + j] + m5[7 * 8 + j];
        m6[1 * 8 + j] = m5[2 * 8 + j] + m5[5 * 8 + j];
        m6[2 * 8 + j] = m5[4 * 8 + j] + m5[3 * 8 + j];
        m6[3 * 8 + j] = m5[6 * 8 + j] + m5[1 * 8 + j];
        m6[4 * 8 + j] = m5[6 * 8 + j] - m5[1 * 8 + j];
        m6[5 * 8 + j] = m5[4 * 8 + j] - m5[3 * 8 + j];
        m6[6 * 8 + j] = m5[2 * 8 + j] - m5[5 * 8 + j];
        m6[7 * 8 + j] = m5[0 * 8 + j] - m5[7 * 8 + j];
    }
    b -= 64;
    for (i = 0; i < 8; i++)
        for (j = 0; j < 8; j++)
            *b++ = (m6[i * 8 + j] + 32) >> 6;
}

void CNvH264decTransform::HadamardLumaDC(short *b)
{
    int i;
    short t0, t1, t2, t3;
    for (i = 0; i < 16; i += 4) {
        t0 = b[i] + b[i + 2];
        t1 = b[i] - b[i + 2];
        t2 = b[i + 1] - b[i + 3];
        t3 = b[i + 1] + b[i + 3];
        b[i] = t0 + t3;
        b[i + 1] = t1 + t2;
        b[i + 2] = t1 - t2;
        b[i + 3] = t0 - t3;
    }
    for (i = 0; i < 4; i++) {
        t0 = b[i] + b[i + 8];
        t1 = b[i] - b[i + 8];
        t2 = b[i + 4] - b[i + 12];
        t3 = b[i + 4] + b[i + 12];
        b[i] = t0 + t3;
        b[i + 4] = t1 + t2;
        b[i + 8] = t1 - t2;
        b[i + 12] = t0 - t3;
    }
}

void CNvH264decTransform::DequantLumaDC(short *c, int qp, unsigned char w)
{
    int per = qp / 6;
    int f = w * nv_dc_luma[qp % 6];
    int i;
    if (qp > 35) {
        int sh = per - 6;
        for (i = 0; i < 16; i++)
            c[i] = (c[i] * f) << sh;
    } else {
        int sh = 6 - per;
        int rnd = 1 << (sh - 1);
        for (i = 0; i < 16; i++)
            c[i] = (c[i] * f + rnd) >> sh;
    }
}

void CNvH264decTransform::HadamardChromaDC(short *b)
{
    int i, j;
    short t0, t1;
    for (i = 0; i < 4; i += 2) {
        t0 = b[i];
        t1 = b[i + 1];
        b[i] = t0 + t1;
        b[i + 1] = t0 - t1;
    }
    for (j = 0; j < 2; j++) {
        t0 = b[j];
        t1 = b[j + 2];
        b[j] = t0 + t1;
        b[j + 2] = t0 - t1;
    }
}

void CNvH264decTransform::DequantChromaDC(short *c, int qp, unsigned char w)
{
    int per = qp / 6;
    int f = w * nv_dc_chroma[qp % 6];
    int i;
    for (i = 0; i < 4; i++)
        c[i] = ((c[i] * f) << per) >> 5;
}

void CNvH264decTransform::ReconLuma4x4(const unsigned char *p, const short *r, unsigned char *d, int stride)
{
    d[0] = clip(p[0] + r[0], 255);
    d[1] = clip(p[1] + r[1], 255);
    d[2] = clip(p[2] + r[2], 255);
    d[3] = clip(p[3] + r[3], 255);
    d += stride;
    d[0] = clip(p[16] + r[4], 255);
    d[1] = clip(p[17] + r[5], 255);
    d[2] = clip(p[18] + r[6], 255);
    d[3] = clip(p[19] + r[7], 255);
    d += stride;
    d[0] = clip(p[32] + r[8], 255);
    d[1] = clip(p[33] + r[9], 255);
    d[2] = clip(p[34] + r[10], 255);
    d[3] = clip(p[35] + r[11], 255);
    d += stride;
    d[0] = clip(p[48] + r[12], 255);
    d[1] = clip(p[49] + r[13], 255);
    d[2] = clip(p[50] + r[14], 255);
    d[3] = clip(p[51] + r[15], 255);
}

void CNvH264decTransform::CopyLuma4x4(const unsigned char *p, unsigned char *d, int stride)
{
    d[0] = p[0];
    d[1] = p[1];
    d[2] = p[2];
    d[3] = p[3];
    d += stride;
    d[0] = p[16];
    d[1] = p[17];
    d[2] = p[18];
    d[3] = p[19];
    d += stride;
    d[0] = p[32];
    d[1] = p[33];
    d[2] = p[34];
    d[3] = p[35];
    d += stride;
    d[0] = p[48];
    d[1] = p[49];
    d[2] = p[50];
    d[3] = p[51];
}

void CNvH264decTransform::ReconChroma4x4(const unsigned char *p, const short *r, unsigned char *d, int stride)
{
    d[0] = clip(p[0] + r[0], 255);
    d[1] = clip(p[1] + r[1], 255);
    d[2] = clip(p[2] + r[2], 255);
    d[3] = clip(p[3] + r[3], 255);
    d += stride;
    d[0] = clip(p[8] + r[4], 255);
    d[1] = clip(p[9] + r[5], 255);
    d[2] = clip(p[10] + r[6], 255);
    d[3] = clip(p[11] + r[7], 255);
    d += stride;
    d[0] = clip(p[16] + r[8], 255);
    d[1] = clip(p[17] + r[9], 255);
    d[2] = clip(p[18] + r[10], 255);
    d[3] = clip(p[19] + r[11], 255);
    d += stride;
    d[0] = clip(p[24] + r[12], 255);
    d[1] = clip(p[25] + r[13], 255);
    d[2] = clip(p[26] + r[14], 255);
    d[3] = clip(p[27] + r[15], 255);
}

void CNvH264decTransform::CopyChroma4x4(const unsigned char *p, unsigned char *d, int stride)
{
    d[0] = p[0];
    d[1] = p[1];
    d[2] = p[2];
    d[3] = p[3];
    d += stride;
    d[0] = p[8];
    d[1] = p[9];
    d[2] = p[10];
    d[3] = p[11];
    d += stride;
    d[0] = p[16];
    d[1] = p[17];
    d[2] = p[18];
    d[3] = p[19];
    d += stride;
    d[0] = p[24];
    d[1] = p[25];
    d[2] = p[26];
    d[3] = p[27];
}
