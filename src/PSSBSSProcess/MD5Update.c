/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MD5_CTX {
    unsigned int buf[4];
    unsigned int bits[2];
    unsigned char in[64];
};

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void byteReverse(unsigned int *buf, unsigned short longs) __asm__("FUN_082316e4");
void MD5Init(struct MD5_CTX *ctx) __asm__("FUN_0823172c");
void MD5Transform(unsigned int buf[4], const unsigned int in[16]) __asm__("FUN_08231760");
void MD5Update(struct MD5_CTX *ctx, const unsigned char *buf, unsigned short len) __asm__("FUN_08231f8c");
void MD5Final(unsigned char *digest, struct MD5_CTX *ctx) __asm__("FUN_08232048");
void obex_md5(unsigned char *digest, const unsigned char *data, unsigned short len) __asm__("FUN_0823210c");

void MD5Update(struct MD5_CTX *ctx, const unsigned char *buf, unsigned short len)
{
    unsigned int t;

    t = ctx->bits[0];
    if ((ctx->bits[0] = t + len) < t)
        ctx->bits[1]++;
    t = 64 - (t & 0x3f);
    if (t > len) {
        bt_memcpy(ctx->in + 64 - t, buf, len);
        return;
    }
    bt_memcpy(ctx->in + 64 - t, buf, (unsigned short)t);
    byteReverse((unsigned int *)ctx->in, 16);
    MD5Transform(ctx->buf, (unsigned int *)ctx->in);
    buf += t;
    len -= t;
    while (len >= 64) {
        bt_memcpy(ctx->in, buf, 64);
        byteReverse((unsigned int *)ctx->in, 16);
        MD5Transform(ctx->buf, (unsigned int *)ctx->in);
        buf += 64;
        len -= 64;
    }
    bt_memcpy(ctx->in, buf, len);
}

void MD5Final(unsigned char *digest, struct MD5_CTX *ctx)
{
    short count;
    unsigned char *p;
    unsigned int bits;

    count = ctx->bits[0] & 0x3f;
    p = ctx->in + count;
    *p++ = 0x80;
    count = 64 - 1 - 8 - count;
    if (count < 0) {
        bt_memset(p, 0, count + 8);
        byteReverse((unsigned int *)ctx->in, 16);
        MD5Transform(ctx->buf, (unsigned int *)ctx->in);
        p = ctx->in;
        count = 56;
    }
    bt_memset(p, 0, count + 8);
    byteReverse((unsigned int *)ctx->in, 14);
    bits = ctx->bits[0];
    ((unsigned int *)ctx->in)[14] = bits << 3;
    ((unsigned int *)ctx->in)[15] = ctx->bits[1] << 3 | bits >> 29;
    MD5Transform(ctx->buf, (unsigned int *)ctx->in);
    byteReverse(ctx->buf, 4);
    bt_memcpy(digest, ctx->buf, 16);
    bt_memset(&ctx, 0, sizeof(ctx));
}

void obex_md5(unsigned char *digest, const unsigned char *data, unsigned short len)
{
    struct MD5_CTX ctx;

    MD5Init(&ctx);
    MD5Update(&ctx, data, len);
    MD5Final(digest, &ctx);
}
