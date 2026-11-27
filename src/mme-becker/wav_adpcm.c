#include <stdlib.h>

struct wp_priv {
    char pad[0x28];
    int align;
    char pad1[0x88 - 0x2c];
    void *src;
    void *cookie;
    void *pool;
};

struct wp_obj {
    int type;
    char *name;
    void *pad2;
    void *pad;
    struct wp_priv *priv;
};

struct wp_pad {
    int type;
    char *name;
    int f8;
    unsigned flags;
    char info[0x460];
    struct wp_obj *filter;
};

struct wp_src {
    char pad[8];
    int (*size)(void *cookie, int *n, int *len);
};

extern int wav_msadpcm_coef[] __asm__("d_08224ed4");
extern int wav_msadpcm_adapt[] __asm__("d_08224f0c");

int MmfAllocateMraPool(void **pool, int n, int count);

short wav_msadpcm_decode(short nib, unsigned char pred, short *s1, short *s2, short *delta)
{
    int c1 = wav_msadpcm_coef[pred * 2];
    int c2 = wav_msadpcm_coef[pred * 2 + 1];
    int p = ((*s1 * c1 + *s2 * c2) >> 8) + *delta * nib;

    if (p > 32767)
        p = 32767;
    else if (p < -32768)
        p = -32768;
    *s2 = *s1;
    *s1 = p;
    *delta = (*delta * wav_msadpcm_adapt[nib & 15]) >> 8;
    if (*delta < 16)
        *delta = 16;
    return p;
}

struct ms_ch {
    unsigned char pred;
    short delta;
    short s1;
    short s2;
};

int wav_msadpcm_block(char *src, int len, short *dst, int channels, int nsamples)
{
    struct ms_ch ch[2];
    int max;
    int out;
    short n;
    short nib;

    len--;
    max = (unsigned short)(nsamples - channels * 7);
    ch[0].pred = *src++;
    if (channels > 1) {
        ch[1].pred = *src++;
        len--;
    }
    ch[0].delta = src[1] << 8 | (unsigned char)src[0];
    src += 2;
    len -= 2;
    if (channels > 1) {
        ch[1].delta = src[1] << 8 | (unsigned char)src[0];
        src += 2;
        len -= 2;
    }
    ch[0].s1 = src[1] << 8 | (unsigned char)src[0];
    src += 2;
    len -= 2;
    if (channels > 1) {
        ch[1].s1 = src[1] << 8 | (unsigned char)src[0];
        src += 2;
        len -= 2;
    }
    ch[0].s2 = src[1] << 8 | (unsigned char)src[0];
    src += 2;
    len -= 2;
    if (channels > 1) {
        ch[1].s2 = src[1] << 8 | (unsigned char)src[0];
        src += 2;
        len -= 2;
    }
    *dst++ = ch[0].s2;
    out = 2;
    if (channels > 1) {
        *dst++ = ch[1].s2;
        out = 4;
    }
    *dst++ = ch[0].s1;
    out += 2;
    if (channels > 1) {
        *dst++ = ch[1].s1;
        out += 2;
    }
    if (len > max)
        len = max;
    for (n = len; n > 0; n--) {
        nib = (unsigned char)*src >> 4;
        if (nib & 8)
            nib |= -16;
        *dst++ = wav_msadpcm_decode(nib, ch[0].pred, &ch[0].s1, &ch[0].s2, &ch[0].delta);
        nib = *src & 15;
        if (nib & 8)
            nib |= -16;
        if (channels > 1)
            *dst++ = wav_msadpcm_decode(nib, ch[1].pred, &ch[1].s1, &ch[1].s2, &ch[1].delta);
        else
            *dst++ = wav_msadpcm_decode(nib, ch[0].pred, &ch[0].s1, &ch[0].s2, &ch[0].delta);
        src++;
        out += 4;
    }
    return out;
}

int wav_pad_set_source(struct wp_pad *p, struct wp_src *src, void *cookie)
{
    int align;
    int n;
    int len;
    int rc;

    if (p == NULL || p->filter == NULL || src == NULL || cookie == NULL)
        return 22;
    if (!(p->flags & 1))
        return 0xfae;
    if (!(p->flags & 8))
        return 0xfb1;
    if ((align = p->filter->priv->align) == 0)
        return 22;
    p->filter->priv->src = src;
    p->filter->priv->cookie = cookie;
    if ((rc = src->size(cookie, &n, &len)) != 0)
        return rc;
    return MmfAllocateMraPool(&p->filter->priv->pool, n, len / align + 50);
}
