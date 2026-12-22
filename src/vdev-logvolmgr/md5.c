#include <string.h>
#include "md5.h"

extern const int md5_order_probe __asm__("d_080666d0");
extern const md5_byte_t md5_padding[64] __asm__("d_080666d4");

static void md5_process(md5_state_t *pms, const md5_byte_t *data) __asm__("FUN_080470c0");

#define ROTATE_LEFT(x, n) (((x) << (n)) | ((x) >> (32 - (n))))

#define F(x, y, z) (((x) & (y)) | (~(x) & (z)))
#define G(x, y, z) (((x) & (z)) | ((y) & ~(z)))
#define H(x, y, z) ((x) ^ (y) ^ (z))
#define I(x, y, z) ((y) ^ ((x) | ~(z)))

#define SET(f, a, b, c, d, k, s, Ti) \
    t = a + f(b, c, d) + X[k] + Ti; \
    a = ROTATE_LEFT(t, s) + b

static void md5_process(md5_state_t *pms, const md5_byte_t *data)
{
    md5_word_t a = pms->abcd[0], b = pms->abcd[1], c = pms->abcd[2], d = pms->abcd[3];
    md5_word_t t;
    md5_word_t xbuf[16];
    const md5_word_t *X;

    if (*((const md5_byte_t *)&md5_order_probe)) {
        if (!((data - (const md5_byte_t *)0) & 3)) {
            X = (const md5_word_t *)data;
        } else {
            memcpy(xbuf, data, 64);
            X = xbuf;
        }
    } else {
        const md5_byte_t *xp = data;
        int i;

        X = xbuf;
        for (i = 0; i < 16; ++i, xp += 4)
            xbuf[i] = xp[0] + (xp[1] << 8) + (xp[2] << 16) + (xp[3] << 24);
    }

    SET(F, a, b, c, d, 0, 7, 0xd76aa478);
    SET(F, d, a, b, c, 1, 12, 0xe8c7b756);
    SET(F, c, d, a, b, 2, 17, 0x242070db);
    SET(F, b, c, d, a, 3, 22, 0xc1bdceee);
    SET(F, a, b, c, d, 4, 7, 0xf57c0faf);
    SET(F, d, a, b, c, 5, 12, 0x4787c62a);
    SET(F, c, d, a, b, 6, 17, 0xa8304613);
    SET(F, b, c, d, a, 7, 22, 0xfd469501);
    SET(F, a, b, c, d, 8, 7, 0x698098d8);
    SET(F, d, a, b, c, 9, 12, 0x8b44f7af);
    SET(F, c, d, a, b, 10, 17, 0xffff5bb1);
    SET(F, b, c, d, a, 11, 22, 0x895cd7be);
    SET(F, a, b, c, d, 12, 7, 0x6b901122);
    SET(F, d, a, b, c, 13, 12, 0xfd987193);
    SET(F, c, d, a, b, 14, 17, 0xa679438e);
    SET(F, b, c, d, a, 15, 22, 0x49b40821);

    SET(G, a, b, c, d, 1, 5, 0xf61e2562);
    SET(G, d, a, b, c, 6, 9, 0xc040b340);
    SET(G, c, d, a, b, 11, 14, 0x265e5a51);
    SET(G, b, c, d, a, 0, 20, 0xe9b6c7aa);
    SET(G, a, b, c, d, 5, 5, 0xd62f105d);
    SET(G, d, a, b, c, 10, 9, 0x02441453);
    SET(G, c, d, a, b, 15, 14, 0xd8a1e681);
    SET(G, b, c, d, a, 4, 20, 0xe7d3fbc8);
    SET(G, a, b, c, d, 9, 5, 0x21e1cde6);
    SET(G, d, a, b, c, 14, 9, 0xc33707d6);
    SET(G, c, d, a, b, 3, 14, 0xf4d50d87);
    SET(G, b, c, d, a, 8, 20, 0x455a14ed);
    SET(G, a, b, c, d, 13, 5, 0xa9e3e905);
    SET(G, d, a, b, c, 2, 9, 0xfcefa3f8);
    SET(G, c, d, a, b, 7, 14, 0x676f02d9);
    SET(G, b, c, d, a, 12, 20, 0x8d2a4c8a);

    SET(H, a, b, c, d, 5, 4, 0xfffa3942);
    SET(H, d, a, b, c, 8, 11, 0x8771f681);
    SET(H, c, d, a, b, 11, 16, 0x6d9d6122);
    SET(H, b, c, d, a, 14, 23, 0xfde5380c);
    SET(H, a, b, c, d, 1, 4, 0xa4beea44);
    SET(H, d, a, b, c, 4, 11, 0x4bdecfa9);
    SET(H, c, d, a, b, 7, 16, 0xf6bb4b60);
    SET(H, b, c, d, a, 10, 23, 0xbebfbc70);
    SET(H, a, b, c, d, 13, 4, 0x289b7ec6);
    SET(H, d, a, b, c, 0, 11, 0xeaa127fa);
    SET(H, c, d, a, b, 3, 16, 0xd4ef3085);
    SET(H, b, c, d, a, 6, 23, 0x04881d05);
    SET(H, a, b, c, d, 9, 4, 0xd9d4d039);
    SET(H, d, a, b, c, 12, 11, 0xe6db99e5);
    SET(H, c, d, a, b, 15, 16, 0x1fa27cf8);
    SET(H, b, c, d, a, 2, 23, 0xc4ac5665);

    SET(I, a, b, c, d, 0, 6, 0xf4292244);
    SET(I, d, a, b, c, 7, 10, 0x432aff97);
    SET(I, c, d, a, b, 14, 15, 0xab9423a7);
    SET(I, b, c, d, a, 5, 21, 0xfc93a039);
    SET(I, a, b, c, d, 12, 6, 0x655b59c3);
    SET(I, d, a, b, c, 3, 10, 0x8f0ccc92);
    SET(I, c, d, a, b, 10, 15, 0xffeff47d);
    SET(I, b, c, d, a, 1, 21, 0x85845dd1);
    SET(I, a, b, c, d, 8, 6, 0x6fa87e4f);
    SET(I, d, a, b, c, 15, 10, 0xfe2ce6e0);
    SET(I, c, d, a, b, 6, 15, 0xa3014314);
    SET(I, b, c, d, a, 13, 21, 0x4e0811a1);
    SET(I, a, b, c, d, 4, 6, 0xf7537e82);
    SET(I, d, a, b, c, 11, 10, 0xbd3af235);
    SET(I, c, d, a, b, 2, 15, 0x2ad7d2bb);
    SET(I, b, c, d, a, 9, 21, 0xeb86d391);

    pms->abcd[0] += a;
    pms->abcd[1] += b;
    pms->abcd[2] += c;
    pms->abcd[3] += d;
}

void md5_init(md5_state_t *pms)
{
    pms->count[0] = pms->count[1] = 0;
    pms->abcd[0] = 0x67452301;
    pms->abcd[1] = 0xefcdab89;
    pms->abcd[2] = 0x98badcfe;
    pms->abcd[3] = 0x10325476;
}

void md5_append(md5_state_t *pms, const md5_byte_t *data, int nbytes)
{
    const md5_byte_t *p = data;
    int left = nbytes;
    int offset = (pms->count[0] >> 3) & 63;
    md5_word_t nbits = (md5_word_t)(nbytes << 3);

    if (nbytes <= 0)
        return;

    pms->count[1] += nbytes >> 29;
    pms->count[0] += nbits;
    if (pms->count[0] < nbits)
        pms->count[1]++;

    if (offset) {
        int copy = (offset + nbytes > 64 ? 64 - offset : nbytes);

        memcpy(pms->buf + offset, p, copy);
        if (offset + copy < 64)
            return;
        p += copy;
        left -= copy;
        md5_process(pms, pms->buf);
    }

    for (; left >= 64; p += 64, left -= 64)
        md5_process(pms, p);

    if (left)
        memcpy(pms->buf, p, left);
}

void md5_finish(md5_state_t *pms, md5_byte_t digest[16])
{
    md5_byte_t data[8];
    int i;

    for (i = 0; i < 8; ++i)
        data[i] = (md5_byte_t)(pms->count[i >> 2] >> ((i & 3) << 3));
    md5_append(pms, md5_padding, ((55 - (pms->count[0] >> 3)) & 63) + 1);
    md5_append(pms, data, 8);
    for (i = 0; i < 16; ++i)
        digest[i] = (md5_byte_t)(pms->abcd[i >> 2] >> ((i & 3) << 3));
}
