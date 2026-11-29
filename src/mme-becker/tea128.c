#include <stddef.h>

typedef unsigned long tea128_u32;

typedef struct {
    tea128_u32 k[4];
} tea128_key_t;

typedef struct {
    tea128_u32 v[2];
} tea128_blk_t;

typedef struct {
    int flags;
    int rounds;
    int active;
    tea128_key_t key;
    tea128_key_t work;
} tea128_ctx_t;

typedef struct {
    unsigned char state[88];
    unsigned char digest[16];
} tea128_md5_t;

extern void *gnmem_memset(void *p, int c, size_t n);
extern tea128_u32 gnencode_endian32(tea128_u32 x, int to);
extern int gnencode_md5(int op, tea128_md5_t *ctx, const void *data, size_t len);

unsigned long tea128_encrypted_size(unsigned long len);

void tea128_init(tea128_ctx_t *ctx, tea128_key_t *key, int rounds, int flags)
{
    int i;

    gnmem_memset(ctx, 0, sizeof(*ctx));
    for (i = 0; i < 4; i++)
        ctx->key.k[i] = key->k[i];
    if (rounds <= 0)
        ctx->rounds = 32;
    else
        ctx->rounds = rounds;
    ctx->work = ctx->key;
    ctx->flags = flags;
}

static int tea128_encrypt(tea128_ctx_t *ctx, const unsigned char *in, unsigned long len, unsigned char *out);
static int tea128_decrypt(tea128_ctx_t *ctx, const unsigned char *in, unsigned long len, unsigned char *out);
static int tea128_pad(const unsigned char *in, unsigned long len, unsigned char *out, unsigned long *outlen);
static int tea128_unpad(const unsigned char *in, unsigned long len, unsigned char *out, unsigned long *outlen);

int tea128(int op, tea128_ctx_t *ctx, unsigned char *in, unsigned long inlen, unsigned char *out,
           unsigned long *outlen)
{
    int err = 0;

    if (ctx == NULL || in == NULL || out == NULL || outlen == NULL)
        return 1;
    switch (op) {
    case 0:
        ctx->active = 1;
        ctx->work = ctx->key;
        break;
    case 1:
        if (ctx->active == 0) {
            err = 2;
            break;
        }
        gnmem_memset(ctx, 0, sizeof(*ctx));
        break;
    case 2:
        if (inlen & 7) {
            err = tea128_pad(in, inlen, out, outlen);
            if (err != 0)
                return err;
            err = tea128_encrypt(ctx, out + 1, *outlen - 1, out + 1);
        } else {
            err = tea128_encrypt(ctx, in, inlen, out);
        }
        break;
    case 3:
        if ((inlen & 7) == 1) {
            err = tea128_decrypt(ctx, in + 1, inlen - 1, in + 1);
            if (err != 0)
                break;
            err = tea128_unpad(in, inlen, out, outlen);
        } else {
            err = tea128_decrypt(ctx, in, inlen, out);
        }
        break;
    default:
        err = 1;
        break;
    }
    return err;
}

static tea128_u32 tea128_swap(tea128_u32 x)
{
    return gnencode_endian32(x, 0);
}

static void tea128_feedback_xor(tea128_ctx_t *ctx, tea128_blk_t *blk)
{
    int i;

    for (i = 0; i < 4; i++)
        ctx->work.k[i] ^= tea128_swap(blk->v[i % 2]);
}

static void tea128_feedback_md5(tea128_ctx_t *ctx, tea128_blk_t *blk)
{
    tea128_md5_t md5;
    tea128_u32 w;
    unsigned char *p, *q;
    int i;

    gnencode_md5(0, &md5, NULL, 0);
    for (i = 0; i < 4; i++) {
        w = blk->v[i % 2];
        gnencode_md5(2, &md5, &w, 4);
    }
    gnencode_md5(1, &md5, NULL, 0);
    p = (unsigned char *)&ctx->work;
    q = md5.digest;
    for (i = 0; i < sizeof(md5.digest); i++)
        p[i] ^= q[i];
}

static void tea128_code(int mode, int rounds, tea128_u32 *v, tea128_u32 *k);

static int tea128_encrypt(tea128_ctx_t *ctx, const unsigned char *in, unsigned long len, unsigned char *out)
{
    tea128_blk_t blk = {{0, 0}};
    tea128_blk_t plain = {{0, 0}};
    unsigned long n;
    unsigned char *p;
    int i;

    if (ctx == NULL || in == NULL || out == NULL)
        return 1;
    if (len & 7)
        return 4;
    for (n = 0; n < len; n += 8) {
        p = (unsigned char *)&blk;
        for (i = 0; i < 8; i++)
            *p++ = *in++;
        plain = blk;
        tea128_code(2, ctx->rounds, blk.v, ctx->work.k);
        p = (unsigned char *)&blk;
        for (i = 0; i < 8; i++)
            *out++ = *p++;
        if (ctx->flags & 1)
            tea128_feedback_xor(ctx, &plain);
        else
            tea128_feedback_md5(ctx, &plain);
    }
    return 0;
}

static int tea128_decrypt(tea128_ctx_t *ctx, const unsigned char *in, unsigned long len, unsigned char *out)
{
    tea128_blk_t blk = {{0, 0}};
    unsigned long n;
    unsigned char *p;
    int i;

    if (ctx == NULL || in == NULL || out == NULL)
        return 1;
    if (len & 7)
        return 4;
    for (n = 0; n < len; n += 8) {
        p = (unsigned char *)&blk;
        for (i = 0; i < 8; i++)
            *p++ = *in++;
        tea128_code(3, ctx->rounds, blk.v, ctx->work.k);
        p = (unsigned char *)&blk;
        for (i = 0; i < 8; i++)
            *out++ = *p++;
        if (ctx->flags & 1)
            tea128_feedback_xor(ctx, &blk);
        else
            tea128_feedback_md5(ctx, &blk);
    }
    return 0;
}

static void tea128_code(int mode, int rounds, tea128_u32 *v, tea128_u32 *k)
{
    tea128_u32 y, z, sum, a, b, c, d;
    int n;

    switch (mode) {
    case 2:
    case 3:
        break;
    default:
        return;
    }
    y = tea128_swap(v[0]);
    z = tea128_swap(v[1]);
    a = tea128_swap(k[0]);
    b = tea128_swap(k[1]);
    c = tea128_swap(k[2]);
    d = tea128_swap(k[3]);
    if (mode == 2) {
        sum = 0;
        for (n = 0; n < rounds; n++) {
            sum += 0x9e3779b9;
            y += ((z << 4) + a) ^ (z + sum) ^ ((z >> 5) + b);
            z += ((y << 4) + c) ^ (y + sum) ^ ((y >> 5) + d);
        }
    } else {
        sum = 0xc6ef3720;
        for (n = 0; n < rounds; n++) {
            z -= ((y << 4) + c) ^ (y + sum) ^ ((y >> 5) + d);
            y -= ((z << 4) + a) ^ (z + sum) ^ ((z >> 5) + b);
            sum -= 0x9e3779b9;
        }
    }
    v[0] = tea128_swap(y);
    v[1] = tea128_swap(z);
}

static int tea128_pad(const unsigned char *in, unsigned long len, unsigned char *out, unsigned long *outlen)
{
    unsigned char pad = 0;
    const unsigned char *src = in;
    unsigned char *dst = out;
    unsigned long size = tea128_encrypted_size(len);
    unsigned long i;

    if (src == NULL || dst == NULL || outlen == NULL)
        return 1;
    if (len & 7)
        pad = 8 - (len & 7);
    if (size > *outlen) {
        *outlen = size;
        return 3;
    }
    *dst++ = pad;
    for (i = 0; i < len; i++)
        *dst++ = *src++;
    return 0;
}

static int tea128_unpad(const unsigned char *in, unsigned long len, unsigned char *out, unsigned long *outlen)
{
    unsigned long i;

    if (out == NULL || in == NULL || outlen == NULL)
        return 1;
    if ((len & 7) != 1)
        return 4;
    len = len - *in++ - 1;
    if (len > *outlen) {
        *outlen = len;
        return 3;
    }
    for (i = 0; i < len; i++)
        *out++ = *in++;
    return 0;
}

unsigned long tea128_encrypted_size(unsigned long len)
{
    unsigned long size = len + 1;
    unsigned long pad = 8 - (len & 7);

    if (pad == 0 || pad == 8)
        return len;
    size += pad;
    return size;
}

unsigned long tea128_unencrypted_size(const unsigned char *buf, unsigned long len)
{
    if ((len & 7) == 0)
        return len;
    if ((len & 7) != 1)
        return 0;
    return len - *buf - 1;
}
