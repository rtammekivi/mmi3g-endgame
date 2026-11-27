/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct md5_ctx {
    unsigned int state[4];
    unsigned int count[2];
    unsigned char buffer[64];
};

extern const unsigned char md5_padding[] __asm__("d_08374e5c");

void md5_transform(unsigned int *state, const unsigned char *block) __asm__("FUN_08159c00");

static inline void md5_encode(unsigned char *out, const unsigned int *in, unsigned int len)
{
    unsigned int i, j;
    for (i = 0, j = 0; j < len; i++, j += 4) {
        out[j] = in[i] & 0xff;
        out[j + 1] = (in[i] >> 8) & 0xff;
        out[j + 2] = (in[i] >> 16) & 0xff;
        out[j + 3] = (in[i] >> 24) & 0xff;
    }
}

void md5_update(md5_ctx *c, const unsigned char *input, unsigned int len) __asm__("FUN_08159960");
void md5_update(md5_ctx *c, const unsigned char *input, unsigned int len)
{
    unsigned int i, index, part;
    index = (c->count[0] >> 3) & 0x3f;
    if ((c->count[0] += len << 3) < (len << 3))
        c->count[1]++;
    c->count[1] += len >> 29;
    part = 64 - index;
    if (len >= part) {
        memcpy(&c->buffer[index], input, part);
        md5_transform(c->state, c->buffer);
        for (i = part; i + 63 < len; i += 64)
            md5_transform(c->state, &input[i]);
        index = 0;
    } else
        i = 0;
    if (len != i)
        memcpy(&c->buffer[index], &input[i], len - i);
}

void md5_init(md5_ctx *c)
{
    c->count[1] = 0;
    c->count[0] = 0;
    c->state[0] = 0x67452301;
    c->state[1] = 0xefcdab89;
    c->state[2] = 0x98badcfe;
    c->state[3] = 0x10325476;
}

void md5_final(md5_ctx *c, unsigned char *digest) __asm__("FUN_08159aa0");
void md5_final(md5_ctx *c, unsigned char *digest)
{
    unsigned char bits[8];
    unsigned char d[16];
    md5_encode(bits, c->count, 8);
    unsigned int index = (c->count[0] >> 3) & 0x3f;
    unsigned int pad = index < 56 ? 56 - index : 120 - index;
    md5_update(c, md5_padding, pad);
    md5_update(c, bits, 8);
    md5_encode(d, c->state, 16);
    memcpy(digest, d, 16);
    c->count[1] = 0;
    c->count[0] = 0;
    c->state[0] = 0x67452301;
    c->state[1] = 0xefcdab89;
    c->state[2] = 0x98badcfe;
    c->state[3] = 0x10325476;
}
