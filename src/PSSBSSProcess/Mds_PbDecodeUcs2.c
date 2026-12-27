/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
char *StarRec_PAL_strstr(const char *a, const char *b) __asm__("FUN_080490f4");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int hex2bin(const char *hex, char *bin);
int CSet_Ucs2HexToUtf8(const char *src, int len, char *dst, int size) __asm__("FUN_08046bc4");
int gsm0_To_utf8(const char *src, int len, char *dst, int size) __asm__("FUN_08046e9c");
int Mds_PbDecodeUcs2Ext(const char *in, int len, char *out, unsigned int max, unsigned short base) __asm__("FUN_081794c8");

extern const char s_80[] __asm__("s_08356e6c");
extern const char s_ffff[] __asm__("s_08356e70");
extern const char s_81[] __asm__("s_08356e78");
extern const char s_82[] __asm__("s_08356e7c");

int Mds_PbDecodeUcs2(const char *in, int len, char *out, unsigned int max) __asm__("FUN_08179590");

static __inline__ int Mds_PbLen(const char *s, int len)
{
    if (len < 0)
        return StarRec_PAL_strlen(s);
    return len;
}

static __inline__ int Mds_PbDecode80(const char *in, int len, char *out, unsigned int max)
{
    int ret;
    const char *p;
    char *end;
    int n;

    if (in == 0 || out == 0)
        ret = 2;
    else {
        n = Mds_PbLen(in, len);
        p = in + 2;
        end = StarRec_PAL_strstr(p, s_ffff);
        if (end != 0)
            ret = CSet_Ucs2HexToUtf8(p, end - p, out, max);
        else
            ret = gsm0_To_utf8(in, n, out, max);
    }
    return ret;
}

static __inline__ int Mds_PbDecode81(const char *in, int len, char *out, unsigned int max)
{
    int ret;
    char *buf;
    int n;
    int cnt;
    unsigned short base;

    if (in == 0 || out == 0)
        ret = 2;
    else {
        n = Mds_PbLen(in, len) / 2;
        buf = internStarRec_PAL_malloc(n);
        if (buf == 0)
            ret = 1;
        else {
            ret = hex2bin(in, buf);
            if (ret == 0) {
                cnt = (unsigned char)buf[1];
                base = (unsigned char)buf[2] << 7;
                if (cnt > n - 3)
                    ret = 4;
                else
                    ret = Mds_PbDecodeUcs2Ext(buf + 3, cnt, out, max, base);
            }
            internStarRec_PAL_free(buf);
        }
    }
    return ret;
}

static __inline__ int Mds_PbDecode82(const char *in, int len, char *out, unsigned int max)
{
    int ret;
    char *buf;
    int n;
    int cnt;
    const unsigned short *base;

    if (in == 0 || out == 0)
        ret = 2;
    else {
        n = Mds_PbLen(in, len) / 2;
        buf = internStarRec_PAL_malloc(n);
        if (buf == 0)
            ret = 1;
        else {
            ret = hex2bin(in, buf);
            if (ret == 0) {
                cnt = (unsigned char)buf[1];
                base = (const unsigned short *)(buf + 2);
                if (cnt > n - 4)
                    ret = 4;
                else
                    ret = Mds_PbDecodeUcs2Ext(buf + 4, cnt, out, max, *base);
            }
            internStarRec_PAL_free(buf);
        }
    }
    return ret;
}

int Mds_PbDecodeUcs2(const char *in, int len, char *out, unsigned int max)
{
    int ret;

    if (StarRec_PAL_strncmp(in, s_80, 2) == 0)
        ret = Mds_PbDecode80(in, len, out, max);
    else if (StarRec_PAL_strncmp(in, s_81, 2) == 0)
        ret = Mds_PbDecode81(in, len, out, max);
    else if (StarRec_PAL_strncmp(in, s_82, 2) == 0)
        ret = Mds_PbDecode82(in, len, out, max);
    else
        ret = gsm0_To_utf8(in, len, out, max);
    return ret;
}
