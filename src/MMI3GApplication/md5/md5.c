/* cflags: -gcc=3.4 -qnx -m4a -Os -fno-regmove -fno-omit-frame-pointer -fno-delayed-branch -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x08a6812a memset=0x08a68268 byteSwap=0x08a74c20 MD5Transform=0x08a74c64 MD5Init=0x08a755f4 MD5Update=0x08a7562c MD5Final=0x08a756f4 endian=0x09778cf4 */
#include <string.h>

typedef unsigned int UWORD32;

struct MD5Context {
	UWORD32 buf[4];
	UWORD32 bytes[2];
	UWORD32 in[16];
};

extern const UWORD32 endian;
void MD5Transform(struct MD5Context *ctx);

void byteSwap(UWORD32 *buf)
{
	int i;
	if (*(const char *)&endian == 'M') {
		for (i = 0; i < 16; i++) {
			UWORD32 t = buf[i];
			t = (t << 16) | (t >> 16);
			buf[i] = ((t & 0xff00ff00) >> 8) | ((t & 0x00ff00ff) << 8);
		}
	}
}

void MD5Init(struct MD5Context *ctx)
{
	ctx->buf[0] = 0x67452301;
	ctx->buf[1] = 0xefcdab89;
	ctx->buf[2] = 0x98badcfe;
	ctx->buf[3] = 0x10325476;

	ctx->bytes[0] = ctx->bytes[1] = 0;
}

void MD5Update(struct MD5Context *ctx, unsigned char const *buf, unsigned len)
{
	UWORD32 t;
	unsigned index;

	t = ctx->bytes[0];
	index = t & 0x3f;
	if (t + len < t)
		ctx->bytes[1]++;
	ctx->bytes[0] = t + len;

	if (index + len > 63) {
		unsigned n = 64 - index;
		memcpy((unsigned char *)ctx->in + index, buf, n);
		byteSwap(ctx->in);
		MD5Transform(ctx);
		buf += n;
		len -= n;
		while (len > 63) {
			memcpy(ctx->in, buf, 64);
			byteSwap(ctx->in);
			MD5Transform(ctx);
			buf += 64;
			len -= 64;
		}
		memcpy(ctx->in, buf, len);
		return;
	}
	memcpy((unsigned char *)ctx->in + index, buf, len);
}

void MD5Final(struct MD5Context *ctx, unsigned char *digest)
{
	unsigned count = ctx->bytes[0] & 0x3f;
	int i;

	((unsigned char *)ctx->in)[count++] = 0x80;
	if (count > 56) {
		memset((unsigned char *)ctx->in + count, 0, 64 - count);
		byteSwap(ctx->in);
		MD5Transform(ctx);
		memset(ctx->in, 0, 56);
	} else {
		memset((unsigned char *)ctx->in + count, 0, 56 - count);
		byteSwap(ctx->in);
	}
	ctx->in[14] = ctx->bytes[0] << 3;
	ctx->in[15] = ctx->bytes[1] << 3 | ctx->bytes[0] >> 29;
	MD5Transform(ctx);
	if (digest) {
		for (i = 0; i < 4; i++) {
			UWORD32 t = ctx->buf[i];
			digest[4 * i] = t;
			t >>= 8;
			digest[4 * i + 1] = t;
			t >>= 8;
			digest[4 * i + 2] = t;
			t >>= 8;
			digest[4 * i + 3] = t;
		}
	}
	memset(ctx, 0, sizeof(*ctx));
}
