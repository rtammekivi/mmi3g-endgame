extern void *hgAlloc(void *ctx, int size, int a, int b, int c);

static __inline__ int hgInRange(unsigned c, unsigned lo, unsigned hi)
{
    return c - lo <= hi - lo;
}

int hgUnicodeValid(unsigned c)
{
    return hgInRange(c, 0, 0x10ffff) && !hgInRange(c, 0xd800, 0xdfff);
}

int hgEncNulTerminated(int enc)
{
    return enc == 0 || enc == 2;
}

int hgEncUnitSize(int enc)
{
    switch (enc) {
    case 0:
    case 1:
    case 2:
    case 3:
        return 1;
    case 4:
        return 2;
    case 5:
        return 4;
    }
    return 0;
}

static __inline__ int hgIsLatin1(int c)
{
    return (unsigned)(c - 1) <= 254;
}

int hgLatin1Size(int c)
{
    return hgIsLatin1(c);
}

int hgUtf8Size(int c)
{
    if (c < 128)
        return 1;
    if (c < 2048)
        return 2;
    if (c <= 0xffff)
        return 3;
    return 4;
}

int hgMUtf8Size(int c)
{
    if (c == 0)
        return 2;
    if (c < 128)
        return 1;
    if (c < 2048)
        return 2;
    if (c <= 0xffff)
        return 3;
    return 4;
}

int hgCesu8Size(int c)
{
    if (c == 0)
        return 2;
    if (c < 128)
        return 1;
    if (c < 2048)
        return 2;
    if (c <= 0xffff)
        return 3;
    return 6;
}

int hgUtf16Size(int c)
{
    if (c <= 0xffff)
        return 1;
    return 2;
}

int hgUtf32Size(int c)
{
    return 1;
}

int hgEncCharSize(int enc, int c)
{
    switch (enc) {
    case 0:
        return hgLatin1Size(c);
    case 1:
        return hgUtf8Size(c);
    case 2:
        return hgMUtf8Size(c);
    case 3:
        return hgCesu8Size(c);
    case 4:
        return hgUtf16Size(c) * 2;
    case 5:
        return hgUtf32Size(c) * 4;
    }
    return 0;
}

int hgLatin1Decode(const unsigned char **pp, const unsigned char *end)
{
    if ((end != 0 && *pp >= end) || **pp == 0)
        return -1;
    return *(*pp)++;
}

int hgUtf8DecodeRaw(const unsigned char **pp, const unsigned char *end)
{
    const unsigned char *p = *pp;

    if (end != 0 && p >= end)
        return -1;
    if (p[0] < 0x80) {
        *pp = p + 1;
        return p[0];
    }
    if (p[0] < 0xc0)
        return -1;
    if (p[0] < 0xe0) {
        if ((end != 0 && p + 2 > end) || !(p[1] & 0x80))
            return -1;
        *pp += 2;
        return (p[0] & 31) << 6 | (p[1] & 63);
    }
    if (p[0] < 0xf0) {
        if ((end != 0 && p + 3 > end) || !(p[1] & p[2] & 0x80))
            return -1;
        *pp += 3;
        return (p[0] & 15) << 12 | (p[1] & 63) << 6 | (p[2] & 63);
    }
    if (p[0] > 0xf4)
        return -1;
    if ((end != 0 && p + 4 > end) || !(p[1] & p[2] & p[3] & 0x80) || (p[0] == 0xf4 && p[1] > 0x8f))
        return -1;
    *pp += 4;
    return (p[0] & 7) << 18 | (p[1] & 63) << 12 | (p[2] & 63) << 6 | (p[3] & 63);
}

int hgUtf8Decode(const unsigned char **pp, const unsigned char *end)
{
    const unsigned char *p = *pp;
    int c = hgUtf8DecodeRaw(&p, end);

    if (c == -1 || hgInRange(c, 0xd800, 0xdfff))
        return -1;
    *pp = p;
    return c;
}

int hgMUtf8Decode(const unsigned char **pp, const unsigned char *end)
{
    const unsigned char *p = *pp;
    int c = hgUtf8DecodeRaw(&p, end);

    if (c == -1 || hgInRange(c, 0xd800, 0xdfff) || **pp == 0)
        return -1;
    *pp = p;
    return c;
}

int hgCesu8Decode(const unsigned char **pp, const unsigned char *end)
{
    const unsigned char *p = *pp;
    int c = hgUtf8DecodeRaw(&p, end);
    int d;

    if (c == -1 || hgInRange(c, 0xdc00, 0xdfff) || **pp == 0)
        return -1;
    if (hgInRange(c, 0xd800, 0xdbff)) {
        d = hgUtf8DecodeRaw(&p, end);
        if (!hgInRange(d, 0xdc00, 0xdfff))
            return -1;
        c = (c - 0xd7c0) << 10 | (d & 1023);
    }
    *pp = p;
    return c;
}

int hgUtf16Decode(const unsigned short **pp, const unsigned short *end)
{
    const unsigned short *p = *pp;

    if ((end != 0 && p >= end) || hgInRange(p[0], 0xdc00, 0xdfff))
        return -1;
    if (!hgInRange(p[0], 0xd800, 0xdbff)) {
        *pp += 1;
        return p[0];
    }
    if ((end != 0 && p + 2 > end) || !hgInRange(p[1], 0xdc00, 0xdfff))
        return -1;
    *pp += 2;
    return (p[0] - 0xd7c0) << 10 | (p[1] & 1023);
}

int hgUtf32Decode(const int **pp, const int *end)
{
    if ((end != 0 && *pp >= end) || !hgUnicodeValid(**pp))
        return -1;
    return *(*pp)++;
}

int hgDecodeChar(int enc, const void **pp, const void *end)
{
    const unsigned char *p0;
    const unsigned char *p1;
    const unsigned char *p2;
    const unsigned char *p3;
    const unsigned short *p4;
    const int *p5;
    int c;

    switch (enc) {
    case 0:
        p0 = *pp;
        c = hgLatin1Decode(&p0, end);
        *pp = p0;
        break;
    case 1:
        p1 = *pp;
        c = hgUtf8Decode(&p1, end);
        *pp = p1;
        break;
    case 2:
        p2 = *pp;
        c = hgMUtf8Decode(&p2, end);
        *pp = p2;
        break;
    case 3:
        p3 = *pp;
        c = hgCesu8Decode(&p3, end);
        *pp = p3;
        break;
    case 4:
        p4 = *pp;
        c = hgUtf16Decode(&p4, end);
        *pp = p4;
        break;
    case 5:
        p5 = *pp;
        c = hgUtf32Decode(&p5, end);
        *pp = p5;
        break;
    default:
        return -1;
    }
    return c;
}

int hgDecodeCharSkip(int enc, const void **pp, const void *end)
{
    int c = hgDecodeChar(enc, pp, end);
    int nul;
    int unit;

    if (c == -1) {
        nul = hgEncNulTerminated(enc);
        unit = hgEncUnitSize(enc);
        do {
            if ((end != 0 && *pp >= end) || (nul && *(const char *)*pp == 0))
                return -1;
            *pp = (const char *)*pp + unit;
            c = hgDecodeChar(enc, pp, end);
        } while (c == -1);
    }
    return c;
}

void hgLatin1Encode(unsigned char **pp, int c)
{
    if (hgIsLatin1(c))
        *(*pp)++ = c;
}

void hgUtf8EncodeRaw(unsigned char **pp, int c)
{
    if (c < 128) {
        *(*pp)++ = c;
    } else if (c < 2048) {
        unsigned char *p = *pp;

        *p++ = c >> 6 | 0xc0;
        *p++ = (c & 63) | 0x80;
        *pp = p;
    } else if (c <= 0xffff) {
        unsigned char *p = *pp;

        *p++ = c >> 12 | 0xe0;
        *p++ = (c >> 6 & 63) | 0x80;
        *p++ = (c & 63) | 0x80;
        *pp = p;
    } else {
        unsigned char *p = *pp;

        *p++ = c >> 18 | 0xf0;
        *p++ = (c >> 12 & 63) | 0x80;
        *p++ = (c >> 6 & 63) | 0x80;
        *p++ = (c & 63) | 0x80;
        *pp = p;
    }
}

void hgUtf8Encode(unsigned char **pp, int c)
{
    hgUtf8EncodeRaw(pp, c);
}

void hgMUtf8Encode(unsigned char **pp, int c)
{
    unsigned char *p;

    if (c == 0) {
        p = *pp;
        *p++ = 0xc0;
        *p++ = 0x80;
        *pp = p;
    } else
        hgUtf8EncodeRaw(pp, c);
}

void hgCesu8Encode(unsigned char **pp, int c)
{
    unsigned char *p;

    if (c == 0) {
        p = *pp;
        *p++ = 0xc0;
        *p++ = 0x80;
        *pp = p;
    } else if (c <= 0xffff)
        hgUtf8EncodeRaw(pp, c);
    else {
        hgUtf8EncodeRaw(pp, (c >> 10) + 0xd7c0);
        hgUtf8EncodeRaw(pp, (c & 1023) | 0xdc00);
    }
}

void hgUtf16Encode(unsigned short **pp, int c)
{
    unsigned short *p;

    if (c <= 0xffff) {
        *(*pp)++ = c;
    } else {
        p = *pp;
        *p++ = (c >> 10) + 0xd7c0;
        *p++ = (c & 1023) + 0xdc00;
        *pp = p;
    }
}

void hgUtf32Encode(int **pp, int c)
{
    *(*pp)++ = c;
}

void hgEncodeChar(int enc, void **pp, int c)
{
    unsigned char *p0;
    unsigned char *p1;
    unsigned char *p2;
    unsigned char *p3;
    unsigned short *p4;
    int *p5;

    switch (enc) {
    case 0:
        p0 = *pp;
        hgLatin1Encode(&p0, c);
        *pp = p0;
        break;
    case 1:
        p1 = *pp;
        hgUtf8Encode(&p1, c);
        *pp = p1;
        break;
    case 2:
        p2 = *pp;
        hgMUtf8Encode(&p2, c);
        *pp = p2;
        break;
    case 3:
        p3 = *pp;
        hgCesu8Encode(&p3, c);
        *pp = p3;
        break;
    case 4:
        p4 = *pp;
        hgUtf16Encode(&p4, c);
        *pp = p4;
        break;
    case 5:
        p5 = *pp;
        hgUtf32Encode(&p5, c);
        *pp = p5;
        break;
    }
}

void *hgjStringDecode(int from, int to, const void *s, const void *end, void **outEnd, void *ctx)
{
    const void *p;
    void *q;
    int nul;
    int size;
    void *r;

    nul = hgEncNulTerminated(to);
    size = nul != 0;
    p = s;
    for (;;) {
        int c = hgDecodeCharSkip(from, &p, end);

        if (c == -1)
            break;
        size += hgEncCharSize(to, c);
    }
    r = hgAlloc(ctx, size, 0, 0, 0);
    if (r == 0) {
        if (outEnd != 0)
            *outEnd = r;
        return 0;
    }
    p = s;
    q = r;
    for (;;) {
        int c = hgDecodeCharSkip(from, &p, end);

        if (c == -1)
            break;
        hgEncodeChar(to, &q, c);
    }
    if (nul)
        *(char *)q = 0;
    if (outEnd != 0)
        *outEnd = q;
    return r;
}
