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

void byteReverse(unsigned int *buf, unsigned short longs)
{
    unsigned char *p = (unsigned char *)buf;

    do {
        *buf++ = (unsigned int)((unsigned)p[3] << 8 | p[2]) << 16 | ((unsigned)p[1] << 8 | p[0]);
        p += 4;
    } while (--longs);
}

void MD5Init(struct MD5_CTX *ctx)
{
    ctx->buf[0] = 0x67452301;
    ctx->buf[1] = 0xefcdab89;
    ctx->buf[2] = 0x98badcfe;
    ctx->buf[3] = 0x10325476;
    ctx->bits[0] = 0;
    ctx->bits[1] = 0;
}
