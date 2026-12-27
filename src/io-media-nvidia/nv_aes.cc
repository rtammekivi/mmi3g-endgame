/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nv_aes {
    int mode;
    unsigned int erk[64];
    unsigned int drk[64];
    unsigned int nr;
};

extern const unsigned int FSb[256] __asm__("d_083751c4");
extern const unsigned int FT0[256] __asm__("d_083755c4");
extern const unsigned int FT1[256] __asm__("d_083759c4");
extern const unsigned int FT2[256] __asm__("d_08375dc4");
extern const unsigned int FT3[256] __asm__("d_083761c4");
extern const unsigned int RSb[256] __asm__("d_083765c4");
extern const unsigned int RT0[256] __asm__("d_083769c4");
extern const unsigned int RT1[256] __asm__("d_08376dc4");
extern const unsigned int RT2[256] __asm__("d_083771c4");
extern const unsigned int RT3[256] __asm__("d_083775c4");
extern const unsigned int RCON[10] __asm__("d_083779c4");
extern int KT_init __asm__("d_083779ec");
extern unsigned int KT0[256] __asm__("d_083823f8");
extern unsigned int KT1[256] __asm__("d_083827f8");
extern unsigned int KT2[256] __asm__("d_08382bf8");
extern unsigned int KT3[256] __asm__("d_08382ff8");

#define BYTE(x, n) ((unsigned char)((x) >> (n)))

#define GET_UINT32(n, b, i) \
    { \
        (n) = ((unsigned int)(b)[(i)] << 24) | ((unsigned int)(b)[(i) + 1] << 16) | ((unsigned int)(b)[(i) + 2] << 8) | ((unsigned int)(b)[(i) + 3]); \
    }

#define PUT_UINT32(n, b, i) \
    { \
        (b)[(i)] = (unsigned char)((n) >> 24); \
        (b)[(i) + 1] = (unsigned char)((n) >> 16); \
        (b)[(i) + 2] = (unsigned char)((n) >> 8); \
        (b)[(i) + 3] = (unsigned char)((n)); \
    }

#define AES_LAST(X, k, S, a, b, c, d) \
    X = RK[k] ^ (S[BYTE(a, 24)] << 24) ^ (S[BYTE(b, 16)] << 16) ^ (S[BYTE(c, 8)] << 8) ^ (S[BYTE(d, 0)])

#define AES_FROUND(X0, X1, X2, X3, Y0, Y1, Y2, Y3) \
    { \
        RK += 4; \
        X0 = RK[0] ^ FT0[BYTE(Y0, 24)] ^ FT1[BYTE(Y1, 16)] ^ FT2[BYTE(Y2, 8)] ^ FT3[BYTE(Y3, 0)]; \
        X1 = RK[1] ^ FT0[BYTE(Y1, 24)] ^ FT1[BYTE(Y2, 16)] ^ FT2[BYTE(Y3, 8)] ^ FT3[BYTE(Y0, 0)]; \
        X2 = RK[2] ^ FT0[BYTE(Y2, 24)] ^ FT1[BYTE(Y3, 16)] ^ FT2[BYTE(Y0, 8)] ^ FT3[BYTE(Y1, 0)]; \
        X3 = RK[3] ^ FT0[BYTE(Y3, 24)] ^ FT1[BYTE(Y0, 16)] ^ FT2[BYTE(Y1, 8)] ^ FT3[BYTE(Y2, 0)]; \
    }

#define AES_RROUND(X0, X1, X2, X3, Y0, Y1, Y2, Y3) \
    { \
        RK += 4; \
        X0 = RK[0] ^ RT0[BYTE(Y0, 24)] ^ RT1[BYTE(Y3, 16)] ^ RT2[BYTE(Y2, 8)] ^ RT3[BYTE(Y1, 0)]; \
        X1 = RK[1] ^ RT0[BYTE(Y1, 24)] ^ RT1[BYTE(Y0, 16)] ^ RT2[BYTE(Y3, 8)] ^ RT3[BYTE(Y2, 0)]; \
        X2 = RK[2] ^ RT0[BYTE(Y2, 24)] ^ RT1[BYTE(Y1, 16)] ^ RT2[BYTE(Y0, 8)] ^ RT3[BYTE(Y3, 0)]; \
        X3 = RK[3] ^ RT0[BYTE(Y3, 24)] ^ RT1[BYTE(Y2, 16)] ^ RT2[BYTE(Y1, 8)] ^ RT3[BYTE(Y0, 0)]; \
    }

int nv_aes_set_key(nv_aes *ctx, const unsigned char *key, unsigned int nbits) __asm__("FUN_08183e60");
int nv_aes_set_key(nv_aes *ctx, const unsigned char *key, unsigned int nbits)
{
    unsigned int i;
    unsigned int *RK;
    unsigned int *SK;

    switch (nbits) {
    case 128:
        ctx->nr = 10;
        break;
    case 192:
        ctx->nr = 12;
        break;
    case 256:
        ctx->nr = 14;
        break;
    default:
        return 0x8000000a;
    }

    RK = ctx->erk;
    for (i = 0; i < (nbits >> 5); i++)
        GET_UINT32(RK[i], key, i * 4);

    switch (nbits) {
    case 128:
        for (i = 0; i < 10; i++, RK += 4) {
            RK[4] = RK[0] ^ RCON[i] ^ (FSb[BYTE(RK[3], 16)] << 24) ^ (FSb[BYTE(RK[3], 8)] << 16) ^
                    (FSb[BYTE(RK[3], 0)] << 8) ^ FSb[BYTE(RK[3], 24)];
            RK[5] = RK[1] ^ RK[4];
            RK[6] = RK[2] ^ RK[5];
            RK[7] = RK[3] ^ RK[6];
        }
        break;
    case 192:
        for (i = 0; i < 8; i++, RK += 6) {
            RK[6] = RK[0] ^ RCON[i] ^ (FSb[BYTE(RK[5], 16)] << 24) ^ (FSb[BYTE(RK[5], 8)] << 16) ^
                    (FSb[BYTE(RK[5], 0)] << 8) ^ FSb[BYTE(RK[5], 24)];
            RK[7] = RK[1] ^ RK[6];
            RK[8] = RK[2] ^ RK[7];
            RK[9] = RK[3] ^ RK[8];
            RK[10] = RK[4] ^ RK[9];
            RK[11] = RK[5] ^ RK[10];
        }
        break;
    case 256:
        for (i = 0; i < 7; i++, RK += 8) {
            RK[8] = RK[0] ^ RCON[i] ^ (FSb[BYTE(RK[7], 16)] << 24) ^ (FSb[BYTE(RK[7], 8)] << 16) ^
                    (FSb[BYTE(RK[7], 0)] << 8) ^ FSb[BYTE(RK[7], 24)];
            RK[9] = RK[1] ^ RK[8];
            RK[10] = RK[2] ^ RK[9];
            RK[11] = RK[3] ^ RK[10];
            RK[12] = RK[4] ^ (FSb[BYTE(RK[11], 24)] << 24) ^ (FSb[BYTE(RK[11], 16)] << 16) ^
                     (FSb[BYTE(RK[11], 8)] << 8) ^ FSb[BYTE(RK[11], 0)];
            RK[13] = RK[5] ^ RK[12];
            RK[14] = RK[6] ^ RK[13];
            RK[15] = RK[7] ^ RK[14];
        }
        break;
    }

    if (KT_init) {
        for (i = 0; i < 256; i++) {
            KT0[i] = RT0[FSb[i]];
            KT1[i] = RT1[FSb[i]];
            KT2[i] = RT2[FSb[i]];
            KT3[i] = RT3[FSb[i]];
        }
        KT_init = 0;
    }

    SK = ctx->drk;
    *SK++ = *RK++;
    *SK++ = *RK++;
    *SK++ = *RK++;
    *SK++ = *RK++;
    for (i = 1; i < ctx->nr; i++) {
        RK -= 8;
        *SK++ = KT0[BYTE(*RK, 24)] ^ KT1[BYTE(*RK, 16)] ^ KT2[BYTE(*RK, 8)] ^ KT3[BYTE(*RK, 0)];
        RK++;
        *SK++ = KT0[BYTE(*RK, 24)] ^ KT1[BYTE(*RK, 16)] ^ KT2[BYTE(*RK, 8)] ^ KT3[BYTE(*RK, 0)];
        RK++;
        *SK++ = KT0[BYTE(*RK, 24)] ^ KT1[BYTE(*RK, 16)] ^ KT2[BYTE(*RK, 8)] ^ KT3[BYTE(*RK, 0)];
        RK++;
        *SK++ = KT0[BYTE(*RK, 24)] ^ KT1[BYTE(*RK, 16)] ^ KT2[BYTE(*RK, 8)] ^ KT3[BYTE(*RK, 0)];
        RK++;
    }
    RK -= 8;
    *SK++ = *RK++;
    *SK++ = *RK++;
    *SK++ = *RK++;
    *SK++ = *RK++;
    return 0;
}

int nv_aes_encrypt(nv_aes *ctx, const unsigned char *in, unsigned char *out) __asm__("FUN_08184300");
int nv_aes_encrypt(nv_aes *ctx, const unsigned char *in, unsigned char *out)
{
    unsigned int *RK, X0, X1, X2, X3, Y0, Y1, Y2, Y3;

    RK = ctx->erk;
    GET_UINT32(X0, in, 0);
    X0 ^= RK[0];
    GET_UINT32(X1, in, 4);
    X1 ^= RK[1];
    GET_UINT32(X2, in, 8);
    X2 ^= RK[2];
    GET_UINT32(X3, in, 12);
    X3 ^= RK[3];
    AES_FROUND(Y0, Y1, Y2, Y3, X0, X1, X2, X3);
    AES_FROUND(X0, X1, X2, X3, Y0, Y1, Y2, Y3);
    AES_FROUND(Y0, Y1, Y2, Y3, X0, X1, X2, X3);
    AES_FROUND(X0, X1, X2, X3, Y0, Y1, Y2, Y3);
    AES_FROUND(Y0, Y1, Y2, Y3, X0, X1, X2, X3);
    AES_FROUND(X0, X1, X2, X3, Y0, Y1, Y2, Y3);
    AES_FROUND(Y0, Y1, Y2, Y3, X0, X1, X2, X3);
    AES_FROUND(X0, X1, X2, X3, Y0, Y1, Y2, Y3);
    AES_FROUND(Y0, Y1, Y2, Y3, X0, X1, X2, X3);
    if (ctx->nr > 10) {
        AES_FROUND(X0, X1, X2, X3, Y0, Y1, Y2, Y3);
        AES_FROUND(Y0, Y1, Y2, Y3, X0, X1, X2, X3);
    }
    if (ctx->nr > 12) {
        AES_FROUND(X0, X1, X2, X3, Y0, Y1, Y2, Y3);
        AES_FROUND(Y0, Y1, Y2, Y3, X0, X1, X2, X3);
    }
    RK += 4;
    AES_LAST(X0, 0, FSb, Y0, Y1, Y2, Y3);
    AES_LAST(X1, 1, FSb, Y1, Y2, Y3, Y0);
    AES_LAST(X2, 2, FSb, Y2, Y3, Y0, Y1);
    AES_LAST(X3, 3, FSb, Y3, Y0, Y1, Y2);
    PUT_UINT32(X0, out, 0);
    PUT_UINT32(X1, out, 4);
    PUT_UINT32(X2, out, 8);
    PUT_UINT32(X3, out, 12);
    return 0;
}

int nv_aes_decrypt(nv_aes *ctx, const unsigned char *in, unsigned char *out) __asm__("FUN_08184f80");
int nv_aes_decrypt(nv_aes *ctx, const unsigned char *in, unsigned char *out)
{
    unsigned int *RK, X0, X1, X2, X3, Y0, Y1, Y2, Y3;

    RK = ctx->drk;
    GET_UINT32(X0, in, 0);
    X0 ^= RK[0];
    GET_UINT32(X1, in, 4);
    X1 ^= RK[1];
    GET_UINT32(X2, in, 8);
    X2 ^= RK[2];
    GET_UINT32(X3, in, 12);
    X3 ^= RK[3];
    AES_RROUND(Y0, Y1, Y2, Y3, X0, X1, X2, X3);
    AES_RROUND(X0, X1, X2, X3, Y0, Y1, Y2, Y3);
    AES_RROUND(Y0, Y1, Y2, Y3, X0, X1, X2, X3);
    AES_RROUND(X0, X1, X2, X3, Y0, Y1, Y2, Y3);
    AES_RROUND(Y0, Y1, Y2, Y3, X0, X1, X2, X3);
    AES_RROUND(X0, X1, X2, X3, Y0, Y1, Y2, Y3);
    AES_RROUND(Y0, Y1, Y2, Y3, X0, X1, X2, X3);
    AES_RROUND(X0, X1, X2, X3, Y0, Y1, Y2, Y3);
    AES_RROUND(Y0, Y1, Y2, Y3, X0, X1, X2, X3);
    if (ctx->nr > 10) {
        AES_RROUND(X0, X1, X2, X3, Y0, Y1, Y2, Y3);
        AES_RROUND(Y0, Y1, Y2, Y3, X0, X1, X2, X3);
    }
    if (ctx->nr > 12) {
        AES_RROUND(X0, X1, X2, X3, Y0, Y1, Y2, Y3);
        AES_RROUND(Y0, Y1, Y2, Y3, X0, X1, X2, X3);
    }
    RK += 4;
    AES_LAST(X0, 0, RSb, Y0, Y3, Y2, Y1);
    AES_LAST(X1, 1, RSb, Y1, Y0, Y3, Y2);
    AES_LAST(X2, 2, RSb, Y2, Y1, Y0, Y3);
    AES_LAST(X3, 3, RSb, Y3, Y2, Y1, Y0);
    PUT_UINT32(X0, out, 0);
    PUT_UINT32(X1, out, 4);
    PUT_UINT32(X2, out, 8);
    PUT_UINT32(X3, out, 12);
    return 0;
}
