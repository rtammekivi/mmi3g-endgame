#include "sse.h"

void mstream_init(MStream *s)
{
    if (s != 0) {
        StarRec_PAL_memset(s, 0, sizeof(*s));
        s->err = 0x30e;
    }
}

static void mstream_swap32(char *p)
{
    char t;

    t = p[0];
    p[0] = p[3];
    p[3] = t;
    t = p[1];
    p[1] = p[2];
    p[2] = t;
}

static int mstream_read(MStream *s, void *dst, int size, int count)
{
    int total, n, avail, ret;

    if (count <= 0)
        return 0;
    total = size * count;
    avail = s->len - s->pos;
    n = count;
    if (avail < total) {
        n = avail / size;
        total = size * n;
    }
    if (n == 0) {
        ret = -1;
        s->err = 0x30e;
    } else {
        StarRec_PAL_memcpy(dst, s->buf + s->pos, total);
        s->pos += total;
        ret = n;
    }
    return ret;
}

static __inline__ int mstream_checkMagic(MStream *s, int magic)
{
    int ret = 0;

    switch (magic) {
    case 0x3020100:
    case 0x3220100:
        s->swap = 0;
        break;
    case 0x10203:
    case 0x12203:
        s->swap = 1;
        break;
    default:
        ret = s->err = 0x30e;
        break;
    }
    return ret;
}

static __inline__ int mstream_readHeader(MStream *s, char *name, int namelen)
{
    int ret;
    MStreamHdr hdr;
    int n;

    if (mstream_read(s, &hdr, sizeof(hdr), 1) != 1)
        ret = s->err = 0x30e;
    else
        ret = mstream_checkMagic(s, hdr.magic);
    if (ret == 0) {
        s->version = hdr.version;
        if (s->swap != 0)
            mstream_swap32((char *)&s->version);
        if (name != 0 && namelen > 0) {
            n = namelen;
            if (n > 64)
                n = 64;
            StarRec_PAL_memcpy(name, hdr.name, n);
            name[namelen - 1] = 0;
        }
    }
    return ret;
}

int mstream_open(MStream *s, char *buf, int len, int mode, char *name, int namelen)
{
    int ret = 0;

    if (s == 0 || buf == 0)
        ret = 0x101;
    else if (len == 0)
        ret = 0x304;
    else if (mode != 0)
        ret = 0x304;
    else {
        s->buf = buf;
        s->len = len;
        s->pos = 0;
        s->err = 0;
        s->f14 = 0;
        s->swap = 0;
        s->version = 0;
        ret = mstream_readHeader(s, name, namelen);
        if (ret != 0)
            mstream_init(s);
    }
    return ret;
}

int mstream_tell(MStream *s)
{
    return s->pos;
}

int mstream_skip4(MStream *s, int n)
{
    if (n * 4 > (int)(s->len - s->pos))
        goto fail;
    s->pos += n * 4;
    return n;
fail:
    s->err = 0x30e;
    return -1;
    return n;
}

int mstream_skip(MStream *s, int n)
{
    if (n > (int)(s->len - s->pos))
        goto fail;
    s->pos += n;
    return n;
fail:
    s->err = 0x30e;
    return -1;
    return n;
}

int mstream_getc(MStream *s, char *c)
{
    int ret;

    if (s->len <= s->pos) {
        ret = -1;
        s->err = 0x30e;
    } else {
        *c = s->buf[s->pos++];
        ret = 1;
    }
    return ret;
}

int mstream_read8(MStream *s, void *dst, int n)
{
    return mstream_read(s, dst, 1, n);
}

void mstream_read16(MStream *s, short *dst, int n)
{
    int i, cnt;

    cnt = mstream_read(s, dst, 2, n);
    if (cnt > 0 && s->swap != 0)
        for (i = 0; i < cnt; i++, dst++)
            *dst = (unsigned short)*dst >> 8 | *dst << 8;
}

int mstream_read32(MStream *s, void *dst)
{
    int ret;

    if (s->len - s->pos < 4) {
        ret = -1;
        s->err = 0x30e;
    } else {
        StarRec_PAL_memcpy(dst, s->buf + s->pos, 4);
        s->pos += 4;
        if (s->swap != 0)
            mstream_swap32(dst);
        ret = 1;
    }
    return ret;
}

int mstream_read32n(MStream *s, char *dst, int n)
{
    int i, cnt;
    char *p;

    cnt = mstream_read(s, dst, 4, n);
    if (cnt > 0 && s->swap != 0) {

        for (i = 0; i < cnt; i++) { p = dst + i * 4;
            { char t = p[0]; p[0] = p[3]; p[3] = t; } { char t = p[1]; p[1] = p[2]; p[2] = t; }
        }
    }
    return cnt;
}

int mstream_readFloats(MStream *s, float *dst, int n)
{
    return mstream_read32n(s, (char *)dst, n);
}

int mstream_readTag(MStream *s, unsigned *type, unsigned *size)
{
    unsigned v;
    int ret = 0x300;

    if (mstream_read32(s, &v) == 1) {
        *size = v & 0xffffff;
        *type = v >> 24;
        ret = 0;
    }
    return ret;
}

int mstream_checkVersion(MStream *s)
{
    unsigned type, size;
    int ret = 0x300;

    if ((int)(s->version >> 24) > 1) {
        ret = mstream_readTag(s, &type, &size);
        if (ret == 0 && type == 2 && size == 0)
            ret = mstream_readTag(s, &type, &size);
    }
    return ret;
}
