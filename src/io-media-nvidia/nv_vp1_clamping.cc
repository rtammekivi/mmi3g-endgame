/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
__asm__(".set _ZTV14CNvClampingVP1, 0x082c274c - 8");
__asm__(".set _ZTV16CNvNoClampingVP1, 0x082c2724 - 8");
__asm__(".global FUN_08286280\n.set FUN_08286280, _Z19CreateNvClampingVP1v");
__asm__(".global FUN_082862a0\n.set FUN_082862a0, _Z21CreateNvNoClampingVP1v");

struct INvClampingVP1 {
    virtual void Block4x4(const short *s, short *d, int stride) = 0;
    virtual void Block8x8(const short *s, short *d, int stride) = 0;
    virtual void Luma16x16(const unsigned char *s, short *d) = 0;
    virtual void Copy16x16(const unsigned char *s, unsigned char *d) = 0;
    virtual void Chroma4x4(const short *s, short *d, int stride) = 0;
    virtual void Chroma8x8(const unsigned char *u, const unsigned char *v, short *d) = 0;
    virtual void CopyChroma8x8(const unsigned char *u, const unsigned char *v, unsigned char *d) = 0;
    virtual void Block2x2(const short *s, short *d, int stride) = 0;
};

struct CNvClampingVP1 : INvClampingVP1 {
    virtual void key();
    void Block4x4(const short *s, short *d, int stride);
    void Block8x8(const short *s, short *d, int stride);
    void Luma16x16(const unsigned char *s, short *d);
    void Copy16x16(const unsigned char *s, unsigned char *d);
    void Chroma4x4(const short *s, short *d, int stride);
    void Chroma8x8(const unsigned char *u, const unsigned char *v, short *d);
    void CopyChroma8x8(const unsigned char *u, const unsigned char *v, unsigned char *d);
    void Block2x2(const short *s, short *d, int stride);
};

struct CNvNoClampingVP1 : INvClampingVP1 {
    virtual void key();
    void Block4x4(const short *s, short *d, int stride);
    void Block8x8(const short *s, short *d, int stride);
    void Luma16x16(const unsigned char *s, short *d);
    void Copy16x16(const unsigned char *s, unsigned char *d);
    void Chroma4x4(const short *s, short *d, int stride);
    void Chroma8x8(const unsigned char *u, const unsigned char *v, short *d);
    void CopyChroma8x8(const unsigned char *u, const unsigned char *v, unsigned char *d);
    void Block2x2(const short *s, short *d, int stride);
};

INvClampingVP1 *CreateNvClampingVP1()
{
    return new CNvClampingVP1;
}

INvClampingVP1 *CreateNvNoClampingVP1()
{
    return new CNvNoClampingVP1;
}

#define CLAMP(v) \
    if (v > 255) \
        v = 255; \
    else if (v < -256) \
        v = -256

void CNvClampingVP1::Block4x4(const short *s, short *d, int stride)
{
    int i, k = 0;
    short v;
    for (i = 0; i < 4; i++) {
        v = s[0];
        CLAMP(v);
        d[k + 0] = v;
        v = s[1];
        CLAMP(v);
        d[k + 1] = v;
        v = s[2];
        CLAMP(v);
        d[k + 2] = v;
        v = s[3];
        CLAMP(v);
        d[k + 3] = v;
        s += 4;
        k += stride;
    }
}

void CNvClampingVP1::Block8x8(const short *s, short *d, int stride)
{
    int i, k = 0;
    short v;
    for (i = 0; i < 8; i++) {
        v = s[0];
        CLAMP(v);
        d[k + 0] = v;
        v = s[1];
        CLAMP(v);
        d[k + 1] = v;
        v = s[2];
        CLAMP(v);
        d[k + 2] = v;
        v = s[3];
        CLAMP(v);
        d[k + 3] = v;
        v = s[4];
        CLAMP(v);
        d[k + 4] = v;
        v = s[5];
        CLAMP(v);
        d[k + 5] = v;
        v = s[6];
        CLAMP(v);
        d[k + 6] = v;
        v = s[7];
        CLAMP(v);
        d[k + 7] = v;
        s += 8;
        k += stride;
    }
}

void CNvClampingVP1::Luma16x16(const unsigned char *s, short *d)
{
    int i, j;
    for (i = 0; i < 16; i++)
        for (j = 0; j < 16; j++)
            *d++ = *s++;
}

void CNvClampingVP1::Copy16x16(const unsigned char *s, unsigned char *d)
{
    int i;
    for (i = 0; i < 256; i++)
        *d++ = *s++;
}

void CNvClampingVP1::Chroma4x4(const short *s, short *d, int stride)
{
    int i, k = 0;
    short v;
    for (i = 0; i < 4; i++) {
        v = s[0];
        CLAMP(v);
        d[k + 0] = v;
        v = s[1];
        CLAMP(v);
        d[k + 2] = v;
        v = s[2];
        CLAMP(v);
        d[k + 4] = v;
        v = s[3];
        CLAMP(v);
        d[k + 6] = v;
        s += 4;
        k += stride;
    }
}

void CNvClampingVP1::Chroma8x8(const unsigned char *u, const unsigned char *v, short *d)
{
    int i, j, k = 0;
    for (i = 0; i < 8; i++)
        for (j = 0; j < 8; j++) {
            d[k] = *u++;
            k += 2;
        }
    k = 1;
    for (i = 0; i < 8; i++)
        for (j = 0; j < 8; j++) {
            d[k] = *v++;
            k += 2;
        }
}

void CNvClampingVP1::CopyChroma8x8(const unsigned char *u, const unsigned char *v, unsigned char *d)
{
    int i;
    for (i = 0; i < 64; i++)
        *d++ = *u++;
    for (i = 0; i < 64; i++)
        *d++ = *v++;
}

void CNvClampingVP1::Block2x2(const short *s, short *d, int stride)
{
    int i, k = 0;
    short v;
    for (i = 0; i < 2; i++) {
        v = s[0];
        CLAMP(v);
        d[k + 0] = v;
        v = s[1];
        CLAMP(v);
        d[k + 1] = v;
        s += 2;
        k += stride;
    }
}

void CNvNoClampingVP1::Block4x4(const short *s, short *d, int stride)
{
    int i, k = 0;
    for (i = 0; i < 4; i++) {
        d[k + 0] = s[0];
        d[k + 1] = s[1];
        d[k + 2] = s[2];
        d[k + 3] = s[3];
        s += 4;
        k += stride;
    }
}

void CNvNoClampingVP1::Block8x8(const short *s, short *d, int stride)
{
    int i, k = 0;
    for (i = 0; i < 8; i++) {
        d[k + 0] = s[0];
        d[k + 1] = s[1];
        d[k + 2] = s[2];
        d[k + 3] = s[3];
        d[k + 4] = s[4];
        d[k + 5] = s[5];
        d[k + 6] = s[6];
        d[k + 7] = s[7];
        s += 8;
        k += stride;
    }
}

void CNvNoClampingVP1::Luma16x16(const unsigned char *s, short *d)
{
    int i, j;
    for (i = 0; i < 16; i++)
        for (j = 0; j < 16; j++)
            *d++ = *s++;
}

void CNvNoClampingVP1::Copy16x16(const unsigned char *s, unsigned char *d)
{
    int i;
    for (i = 0; i < 256; i++)
        *d++ = *s++;
}

void CNvNoClampingVP1::Chroma4x4(const short *s, short *d, int stride)
{
    int i, k = 0;
    for (i = 0; i < 4; i++) {
        d[k + 0] = s[0];
        d[k + 2] = s[1];
        d[k + 4] = s[2];
        d[k + 6] = s[3];
        s += 4;
        k += stride;
    }
}

void CNvNoClampingVP1::Chroma8x8(const unsigned char *u, const unsigned char *v, short *d)
{
    int i, j, k = 0;
    for (i = 0; i < 8; i++)
        for (j = 0; j < 8; j++) {
            d[k] = *u++;
            k += 2;
        }
    k = 1;
    for (i = 0; i < 8; i++)
        for (j = 0; j < 8; j++) {
            d[k] = *v++;
            k += 2;
        }
}

void CNvNoClampingVP1::CopyChroma8x8(const unsigned char *u, const unsigned char *v, unsigned char *d)
{
    int i;
    for (i = 0; i < 64; i++)
        *d++ = *u++;
    for (i = 0; i < 64; i++)
        *d++ = *v++;
}

void CNvNoClampingVP1::Block2x2(const short *s, short *d, int stride)
{
    int i, k = 0;
    for (i = 0; i < 2; i++) {
        d[k + 0] = s[0];
        d[k + 1] = s[1];
        s += 2;
        k += stride;
    }
}
