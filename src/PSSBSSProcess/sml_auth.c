/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

typedef unsigned int uint32;

struct MD5Context {
    uint32 buf[4];
    uint32 bits[2];
    unsigned char in[64];
};

struct sml_buf {
    char pad00[8];
    unsigned short len;
    unsigned short pos;
    unsigned short size;
    char pad0e[2];
    unsigned char *data;
};

struct sml_b64 {
    unsigned char b[4];
    unsigned char cnt;
};

struct sml_cred {
    char *type;
    char *data;
    char *format;
    unsigned short len;
    char *out;
    unsigned short outlen;
};

struct sml_auth {
    char pad00[4];
    char *user;
    char *pwd;
};

struct sml_session {
    int a;
    int pad04;
    int b;
    int pad0c;
    int c;
    union {
        short d;
    } u;
};

extern const char sml_authBasic[] __asm__("s_082e5edc");
extern const char sml_authMd5[] __asm__("s_082e5ef0");
extern const char sml_authMac[] __asm__("s_082e5f00");
extern const char sml_lit[] __asm__("d_082e5f10");
extern int d_083d46cc[] __asm__("d_083d46cc");
extern int d_083d470c[] __asm__("d_083d470c");
extern short d_083d4718 __asm__("d_083d4718");
extern unsigned int d_083d4550 __asm__("d_083d4550");

void bt_memcpy(void *d, const void *s, unsigned short n) __asm__("FUN_081d5c38");
void bt_memset(void *p, int c, int n) __asm__("FUN_081d5c7c");
unsigned short bt_os_strlen(const char *s) __asm__("FUN_081d5cac");
unsigned char bt_os_strcmp(const char *a, const char *b) __asm__("FUN_081d5c94");
void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");
void FUN_080c4350(int a, int b);

int sml_b64Encode(struct sml_buf *out, struct sml_buf *in, struct sml_b64 *sv, int last) __asm__("FUN_080d76dc");

void MD5Init(struct MD5Context *ctx) __asm__("FUN_080d785c");
void MD5Init(struct MD5Context *ctx)
{
    ctx->buf[0] = 0x67452301;
    ctx->buf[1] = 0xefcdab89;
    ctx->buf[2] = 0x98badcfe;
    ctx->buf[3] = 0x10325476;
    ctx->bits[0] = 0;
    ctx->bits[1] = 0;
}

int sml_b64Digest(char *dest, unsigned char *digest) __asm__("FUN_080d7890");
int sml_b64Digest(char *dest, unsigned char *digest)
{
    struct sml_buf in, out;
    struct sml_b64 sv;

    bt_memset(&sv, 0, 5);
    in.len = 16;
    in.size = 16;
    in.data = digest;
    in.pos = 0;
    out.size = 25;
    out.data = (unsigned char *)dest;
    out.len = 0;
    out.pos = 0;
    sml_b64Encode(&out, &in, &sv, 1);
    dest[out.len] = 0;
    return out.len;
}

int sml_SetSession(struct sml_session *s, int x) __asm__("FUN_080d7908");
int sml_SetSession(struct sml_session *s, int x)
{
    d_083d46cc[15] = s->a;
    d_083d470c[1] = s->b;
    d_083d470c[2] = s->c;
    d_083d4718 = s->u.d;
    d_083d470c[0] = x;
    FUN_080c4350(2, 0x191);
    return (d_083d4550 & 8) ? 2 : 0;
}

int sml_EncodeCred(struct sml_cred *c) __asm__("FUN_080d795c");
int sml_EncodeCred(struct sml_cred *c)
{
    int ret;

    if (bt_os_strcmp(c->type, sml_authBasic) == 0) {
        c->out = 0;
        return 0;
    }
    if (bt_os_strcmp(c->type, sml_authMd5) == 0 ||
        bt_os_strcmp(c->type, sml_authMac) == 0) {
        struct sml_buf in, out;
        struct sml_b64 sv;
        unsigned short n;

        bt_memset(&sv, 0, 5);
        n = (c->len * 4 + 4) / 3 + 4;
        c->out = internStarRec_PAL_malloc(n);
        if (c->out == 0) {
            ret = 12;
        } else {
            out.size = n;
            out.pos = 0;
            out.len = 0;
            out.data = (unsigned char *)c->out;
            in.data = (unsigned char *)c->data;
            in.len = c->len;
            in.size = c->len;
            in.pos = 0;
            sml_b64Encode(&out, &in, &sv, 1);
            out.data[out.len] = 0;
            c->outlen = out.len;
            c->format = (char *)sml_lit;
            ret = 0;
        }
        return ret;
    } else {
        c->out = c->data;
        c->outlen = c->len;
    }
    return 0;
}


void byteReverse(unsigned char *buf, unsigned short longs) __asm__("FUN_080d7a60");
void byteReverse(unsigned char *buf, unsigned short longs)
{
    uint32 t;
    unsigned char *p = buf;

    do {
        t = (uint32)((unsigned)p[3] << 8 | p[2]) << 16 |
            ((unsigned)p[1] << 8 | p[0]);
        *(uint32 *)buf = t;
        buf += 4;
        p += 4;
    } while (--longs);
}

#define F1(x, y, z) (z ^ (x & (y ^ z)))
#define F2(x, y, z) F1(z, x, y)
#define F3(x, y, z) (x ^ y ^ z)
#define F4(x, y, z) (y ^ (x | ~z))

#define MD5STEP(f, w, x, y, z, data, s) \
    ( w += f(x, y, z) + data,  w = (w<<s | w>>(32-s)) + x )

void MD5Transform(uint32 buf[4], uint32 const in[16]) __asm__("FUN_080d7aa8");
void MD5Transform(uint32 buf[4], uint32 const in[16])
{
    register uint32 a, b, c, d;

    a = buf[0];
    b = buf[1];
    c = buf[2];
    d = buf[3];

    MD5STEP(F1, a, b, c, d, in[0] + 0xd76aa478, 7);
    MD5STEP(F1, d, a, b, c, in[1] + 0xe8c7b756, 12);
    MD5STEP(F1, c, d, a, b, in[2] + 0x242070db, 17);
    MD5STEP(F1, b, c, d, a, in[3] + 0xc1bdceee, 22);
    MD5STEP(F1, a, b, c, d, in[4] + 0xf57c0faf, 7);
    MD5STEP(F1, d, a, b, c, in[5] + 0x4787c62a, 12);
    MD5STEP(F1, c, d, a, b, in[6] + 0xa8304613, 17);
    MD5STEP(F1, b, c, d, a, in[7] + 0xfd469501, 22);
    MD5STEP(F1, a, b, c, d, in[8] + 0x698098d8, 7);
    MD5STEP(F1, d, a, b, c, in[9] + 0x8b44f7af, 12);
    MD5STEP(F1, c, d, a, b, in[10] + 0xffff5bb1, 17);
    MD5STEP(F1, b, c, d, a, in[11] + 0x895cd7be, 22);
    MD5STEP(F1, a, b, c, d, in[12] + 0x6b901122, 7);
    MD5STEP(F1, d, a, b, c, in[13] + 0xfd987193, 12);
    MD5STEP(F1, c, d, a, b, in[14] + 0xa679438e, 17);
    MD5STEP(F1, b, c, d, a, in[15] + 0x49b40821, 22);

    MD5STEP(F2, a, b, c, d, in[1] + 0xf61e2562, 5);
    MD5STEP(F2, d, a, b, c, in[6] + 0xc040b340, 9);
    MD5STEP(F2, c, d, a, b, in[11] + 0x265e5a51, 14);
    MD5STEP(F2, b, c, d, a, in[0] + 0xe9b6c7aa, 20);
    MD5STEP(F2, a, b, c, d, in[5] + 0xd62f105d, 5);
    MD5STEP(F2, d, a, b, c, in[10] + 0x02441453, 9);
    MD5STEP(F2, c, d, a, b, in[15] + 0xd8a1e681, 14);
    MD5STEP(F2, b, c, d, a, in[4] + 0xe7d3fbc8, 20);
    MD5STEP(F2, a, b, c, d, in[9] + 0x21e1cde6, 5);
    MD5STEP(F2, d, a, b, c, in[14] + 0xc33707d6, 9);
    MD5STEP(F2, c, d, a, b, in[3] + 0xf4d50d87, 14);
    MD5STEP(F2, b, c, d, a, in[8] + 0x455a14ed, 20);
    MD5STEP(F2, a, b, c, d, in[13] + 0xa9e3e905, 5);
    MD5STEP(F2, d, a, b, c, in[2] + 0xfcefa3f8, 9);
    MD5STEP(F2, c, d, a, b, in[7] + 0x676f02d9, 14);
    MD5STEP(F2, b, c, d, a, in[12] + 0x8d2a4c8a, 20);

    MD5STEP(F3, a, b, c, d, in[5] + 0xfffa3942, 4);
    MD5STEP(F3, d, a, b, c, in[8] + 0x8771f681, 11);
    MD5STEP(F3, c, d, a, b, in[11] + 0x6d9d6122, 16);
    MD5STEP(F3, b, c, d, a, in[14] + 0xfde5380c, 23);
    MD5STEP(F3, a, b, c, d, in[1] + 0xa4beea44, 4);
    MD5STEP(F3, d, a, b, c, in[4] + 0x4bdecfa9, 11);
    MD5STEP(F3, c, d, a, b, in[7] + 0xf6bb4b60, 16);
    MD5STEP(F3, b, c, d, a, in[10] + 0xbebfbc70, 23);
    MD5STEP(F3, a, b, c, d, in[13] + 0x289b7ec6, 4);
    MD5STEP(F3, d, a, b, c, in[0] + 0xeaa127fa, 11);
    MD5STEP(F3, c, d, a, b, in[3] + 0xd4ef3085, 16);
    MD5STEP(F3, b, c, d, a, in[6] + 0x04881d05, 23);
    MD5STEP(F3, a, b, c, d, in[9] + 0xd9d4d039, 4);
    MD5STEP(F3, d, a, b, c, in[12] + 0xe6db99e5, 11);
    MD5STEP(F3, c, d, a, b, in[15] + 0x1fa27cf8, 16);
    MD5STEP(F3, b, c, d, a, in[2] + 0xc4ac5665, 23);

    MD5STEP(F4, a, b, c, d, in[0] + 0xf4292244, 6);
    MD5STEP(F4, d, a, b, c, in[7] + 0x432aff97, 10);
    MD5STEP(F4, c, d, a, b, in[14] + 0xab9423a7, 15);
    MD5STEP(F4, b, c, d, a, in[5] + 0xfc93a039, 21);
    MD5STEP(F4, a, b, c, d, in[12] + 0x655b59c3, 6);
    MD5STEP(F4, d, a, b, c, in[3] + 0x8f0ccc92, 10);
    MD5STEP(F4, c, d, a, b, in[10] + 0xffeff47d, 15);
    MD5STEP(F4, b, c, d, a, in[1] + 0x85845dd1, 21);
    MD5STEP(F4, a, b, c, d, in[8] + 0x6fa87e4f, 6);
    MD5STEP(F4, d, a, b, c, in[15] + 0xfe2ce6e0, 10);
    MD5STEP(F4, c, d, a, b, in[6] + 0xa3014314, 15);
    MD5STEP(F4, b, c, d, a, in[13] + 0x4e0811a1, 21);
    MD5STEP(F4, a, b, c, d, in[4] + 0xf7537e82, 6);
    MD5STEP(F4, d, a, b, c, in[11] + 0xbd3af235, 10);
    MD5STEP(F4, c, d, a, b, in[2] + 0x2ad7d2bb, 15);
    MD5STEP(F4, b, c, d, a, in[9] + 0xeb86d391, 21);

    buf[0] += a;
    buf[1] += b;
    buf[2] += c;
    buf[3] += d;
}

void MD5Update(struct MD5Context *ctx, unsigned char const *buf, unsigned short len) __asm__("FUN_080d82d4");
void MD5Update(struct MD5Context *ctx, unsigned char const *buf, unsigned short len)
{
    uint32 t;

    t = ctx->bits[0];
    if ((ctx->bits[0] = t + len) < t)
        ctx->bits[1]++;

    t = 64 - (t & 0x3f);
    if (t > len) {
        bt_memcpy(ctx->in + 64 - t, buf, len);
        return;
    }
    bt_memcpy(ctx->in + 64 - t, buf, t);
    byteReverse(ctx->in, 16);
    MD5Transform(ctx->buf, (uint32 *)ctx->in);
    buf += t;
    len -= t;

    while (len >= 64) {
        bt_memcpy(ctx->in, buf, 64);
        byteReverse(ctx->in, 16);
        MD5Transform(ctx->buf, (uint32 *)ctx->in);
        buf += 64;
        len -= 64;
    }

    bt_memcpy(ctx->in, buf, len);
}

void MD5Final(unsigned char digest[16], struct MD5Context *ctx) __asm__("FUN_080d8390");
void MD5Final(unsigned char digest[16], struct MD5Context *ctx)
{
    short count;
    unsigned char *p;

    count = ctx->bits[0] & 0x3F;
    p = ctx->in + count;
    *p++ = 0x80;
    count = 56 - 1 - count;
    if (count < 0) {
        bt_memset(p, 0, count + 8);
        byteReverse(ctx->in, 16);
        MD5Transform(ctx->buf, (uint32 *)ctx->in);
        p = ctx->in;
        count = 56;
    }
    bt_memset(p, 0, count + 8);
    byteReverse(ctx->in, 14);

    ((unsigned long *)ctx->in)[14] = ctx->bits[0] << 3;
    ((unsigned long *)ctx->in)[15] = ctx->bits[1] << 3 | ctx->bits[0] >> 29;

    MD5Transform(ctx->buf, (uint32 *)ctx->in);
    byteReverse((unsigned char *)ctx->buf, 4);
    bt_memcpy(digest, ctx->buf, 16);
    bt_memset(&ctx, 0, sizeof(ctx));
}

void sml_MD5Auth(struct sml_auth *a, char *dest) __asm__("FUN_080d8454");
void sml_MD5Auth(struct sml_auth *a, char *dest)
{
    struct MD5Context ctx;
    unsigned char digest[16];

    MD5Init(&ctx);
    MD5Update(&ctx, (unsigned char *)a->user, bt_os_strlen(a->user));
    MD5Update(&ctx, (unsigned char *)sml_lit + 4, 1);
    MD5Update(&ctx, (unsigned char *)a->pwd, bt_os_strlen(a->pwd));
    MD5Final(digest, &ctx);
    sml_b64Digest(dest, digest);
}

extern const char sml_colon[] __asm__("s_082e5f14");

struct sml_cred2 {
    char *type;
    char *user;
    char *pwd;
    char *data;
    short len;
    char pad12[6];
    char *out;
    unsigned short outlen;
    char pad1e[2];
    char *format;
};

static __inline__ int sml_SetMd5Cred(struct sml_cred2 *c, char *nonce, unsigned short nlen)
{
    struct MD5Context ctx;
    unsigned char digest[16];
    char buf[28];

    if (nonce == 0 || nlen == 0)
        return 18;
    if ((c->data == 0 && c->pwd == 0) ||
        (c->data != 0 && (c->pwd != 0 || bt_os_strlen(c->data) > 25)))
        return 18;
    c->out = internStarRec_PAL_malloc(25);
    if (c->out == 0)
        return 12;
    if (c->pwd != 0) {
        sml_MD5Auth((struct sml_auth *)c, buf);
        MD5Init(&ctx);
        MD5Update(&ctx, (unsigned char *)buf, bt_os_strlen(buf));
    } else {
        MD5Init(&ctx);
        MD5Update(&ctx, (unsigned char *)c->data, bt_os_strlen(c->data));
    }
    MD5Update(&ctx, (unsigned char *)sml_colon, 1);
    MD5Update(&ctx, (unsigned char *)nonce, nlen);
    MD5Final(digest, &ctx);
    c->outlen = sml_b64Digest(c->out, digest);
    c->format = (char *)sml_lit;
    return 0;
}

typedef unsigned short __attribute__((may_alias)) sml_u16a;
enum sml_size { SML_SIZE_MAX = 0x7fff } __attribute__((packed));
enum sml_count { SML_COUNT_MAX = 0x7fff } __attribute__((packed));

int sml_SetCredData(struct sml_cred2 *c, char *nonce, unsigned short nlen) __asm__("FUN_080d84d8");
int sml_SetCredData(struct sml_cred2 *c, char *nonce, unsigned short nlen)
{
    int ret;

    if (bt_os_strcmp(c->type, sml_authBasic) == 0) {
        c->format = 0;
        if (c->pwd == 0) {
            ret = 18;
        } else {
            struct {
                char pad00[8];
                unsigned short len;
                sml_u16a pos;
                enum sml_size size;
                char pad0e[2];
                unsigned char *data;
            } in;
            struct {
                char pad00[8];
                unsigned short len;
                sml_u16a pos;
                unsigned short size;
                char pad0e[2];
                unsigned char *data;
            } out;
            struct sml_b64 sv;
            unsigned short n, plen, ulen;

            bt_memset(&sv, 0, 5);
            plen = bt_os_strlen(c->pwd);
            ulen = bt_os_strlen(c->user);
            n = ((ulen + plen) * 4 + 4) / 3 + 4;
            c->out = internStarRec_PAL_malloc(n);
            if (c->out == 0) {
                ret = 12;
            } else {
                register unsigned char *p __asm__ ("r0") = (unsigned char *)c->out;
                register sml_u16a *pos __asm__ ("r1");

                out.size = n;
                pos = &out.pos;
                __asm__ ("");
                *pos = 0;
                *(unsigned char **)&out.data = p;
                *(enum sml_count *)&out.len = 0;
                in.size = ulen;
                *(unsigned short *)&in.len = ulen;
                *(short **)&in.data = (short *)c->user;
                in.pos = 0;
                sml_b64Encode((struct sml_buf *)&out, (struct sml_buf *)&in, &sv, 0);
                in.data = (unsigned char *)sml_colon;
                in.len = 1;
                in.size = 1;
                in.pos = 0;
                sml_b64Encode((struct sml_buf *)&out, (struct sml_buf *)&in, &sv, 0);
                in.len = plen;
                in.size = plen;
                *(enum sml_count *)&in.pos = 0;
                in.data = (unsigned char *)c->pwd;
                sml_b64Encode((struct sml_buf *)&out, (struct sml_buf *)&in, &sv, 1);
                out.data[out.len] = 0;
                c->outlen = out.len;
                ret = 0;
            }
        }
        return ret;
    } else if (bt_os_strcmp(c->type, sml_authMd5) == 0 ||
               bt_os_strcmp(c->type, sml_authMac) == 0) {
        return sml_SetMd5Cred(c, nonce, nlen);
    } else {
        short dl;
        char *d;
        if ((d = c->data) == 0 || (dl = c->len) == 0)
            return 18;
        c->out = d;
        c->format = c->pwd;
        c->outlen = dl;
        return 0;
    }
}
