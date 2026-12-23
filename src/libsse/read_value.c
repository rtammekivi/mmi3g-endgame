#include "sse.h"

extern const char nameGainAndShape[] __asm__("d_0003cc68");
extern const char nameGainOnly[] __asm__("d_0003cc78");
extern const char nameInput3[] __asm__("d_0003cc84");
extern const char nameInput2[] __asm__("d_0003cc90");
extern const char nameInput1[] __asm__("d_0003cc9c");
extern const char nameInput0[] __asm__("d_0003cca8");
extern const char nameNoInput[] __asm__("d_0003ccb4");
extern const char nameHFETime[] __asm__("d_0003ccc0");
extern const char nameHFEFreq[] __asm__("d_0003cccc");
extern const char nameLookAheadLimit[] __asm__("d_0003ccd8");
extern const char nameHardLimit[] __asm__("d_0003ccec");
extern const char nameCombined[] __asm__("d_0003ccfc");
extern const char nameMultiChannel[] __asm__("d_0003cd08");
extern const char nameSingleChannel[] __asm__("d_0003cd18");
extern const char nameFixedMix[] __asm__("d_0003cd2c");
extern const char nameAgileMix[] __asm__("d_0003cd38");
extern const char nameStickyMix[] __asm__("d_0003cd44");
extern const char nameMethodCc[] __asm__("d_0003cd54");
extern const char nameMethodB[] __asm__("d_0003cd60");
extern const char nameDualMicAdapt1[] __asm__("d_0003cd6c");
extern const char nameDualMicFix[] __asm__("d_0003cd80");
extern const char nameAdaptiveBeam2[] __asm__("d_0003cd90");
extern const char nameAdaptiveBeam1[] __asm__("d_0003cda4");
extern const char nameFilterSumBeam[] __asm__("d_0003cdb8");
extern const char nameDelaySumBeam[] __asm__("d_0003cdcc");
extern const char nameAcousticEchoPos2[] __asm__("d_0003cddc");
extern const char nameAcousticEchoPos1[] __asm__("d_0003cdf0");
extern const char namePassThroughVR[] __asm__("d_0003ce04");
extern const char namePassThroughHF[] __asm__("d_0003ce18");
extern const char namePassThrough[] __asm__("d_0003ce2c");
extern const char nameVoiceRecog[] __asm__("d_0003ce3c");
extern const char nameHandsFree[] __asm__("d_0003ce4c");
extern const char nameDisabled[] __asm__("d_0003ce5c");
extern const char nameOff[] __asm__("d_0003ce68");
extern const char nameOn[] __asm__("d_0003ce70");
extern const char g_blank[] __asm__("d_0003b264") __attribute__((visibility("hidden")));
extern const char g_flag_blank[] __asm__("d_0003b268") __attribute__((visibility("hidden")));
extern unsigned int StarRec_PAL_strspn(const char *s, const char *set);
extern unsigned int StarRec_PAL_strcspn(const char *s, const char *set);
extern int StarRec_PAL_strcmp(const char *a, const char *b);
extern char *StarRec_PAL_strcpy(char *dst, const char *src);
extern int StarRec_PAL_atoi32(const char *s);
extern double StarRec_PAL_atof(const char *s);
extern unsigned int table_lookup(int i);
extern int is_unsigned_numeric(const char *s);
extern int is_signed_numeric(const char *s);
extern int parse_uint(const char *s);
extern int hex_parse(const char *s);

int read_value(const char *text, int elem, void *buf, unsigned int *size, int *count)
{
    char token[256];
    char pair[3];
    const char *p = text;
    char *out = buf;
    int ret = 0;
    int max;
    int n = 0;
    int real = 1;
    const unsigned int width = table_lookup(elem);
    const char *blank = g_blank;

    if (size == 0 || text == 0)
        return 0x101;
    if (width == 0)
        return 0x117;
    max = *size / width;
    if (elem == 9)
        max *= 2;
    if (elem == 29) {
        max = 8;
        blank = g_flag_blank;
    }
    while (*p != 0) {
        int len;

        p += StarRec_PAL_strspn(p, blank);
        if (*p == 0)
            break;
        len = StarRec_PAL_strcspn(p, blank);
        if (len == 0 || len > 255)
            break;
        n++;
        StarRec_PAL_strncpy(token, p, len);
        token[len] = 0;
        p += len;
        if (out != 0 && n <= max) {
            switch (elem) {
            case 0:
                if (is_signed_numeric(token)) {
                    const int v = StarRec_PAL_atoi32(token);

                    if (v >= -128 && v <= 127)
                        *(*(signed char **)&out)++ = v;
                    else
                        ret = 0x10f;
                } else
                    ret = 0x10f;
                break;
            case 1:
                if (is_unsigned_numeric(token)) {
                    const unsigned int v = parse_uint(token);

                    if (v <= 255)
                        *out++ = v;
                    else
                        ret = 0x10f;
                } else
                    ret = 0x10f;
                break;
            case 2:
                if (is_signed_numeric(token)) {
                    const int v = StarRec_PAL_atoi32(token);

                    if (v >= -32768 && v <= 32767) {
                        *(short *)out = v;
                        out += 2;
                    } else
                        ret = 0x10f;
                } else
                    ret = 0x10f;
                break;
            case 3:
                if (is_unsigned_numeric(token)) {
                    const unsigned int v = parse_uint(token);

                    if (v <= 65535) {
                        *(unsigned short *)out = v;
                        out += 2;
                    } else
                        ret = 0x10f;
                } else
                    ret = 0x10f;
                break;
            case 4:
                if (is_signed_numeric(token)) {
                    *(int *)out = StarRec_PAL_atoi32(token);
                    out += 4;
                } else
                    ret = 0x10f;
                break;
            case 5:
                if (is_unsigned_numeric(token)) {
                    *(unsigned int *)out = parse_uint(token);
                    out += 4;
                } else
                    ret = 0x10f;
                break;
            case 6: {
                const double v = StarRec_PAL_atof(token);

                if (v < -3.4028234663852886e38 || v > 3.4028234663852886e38)
                    ret = 0x10f;
                else {
                    *(float *)out = v;
                    out += 4;
                }
                break;
            }
            case 7:
                *(double *)out = StarRec_PAL_atof(token);
                out += 8;
                break;
            case 9: {
                const double v = StarRec_PAL_atof(token);

                if (v < -3.4028234663852886e38 || v > 3.4028234663852886e38)
                    ret = 0x10f;
                else {
                    if (real)
                        *(float *)out = v;
                    else {
                        out += 4;
                        *(float *)out = v;
                        out += 4;
                    }
                    real ^= 1;
                }
                break;
            }
            case 17: {
                const unsigned int v = hex_parse(token);

                if (v <= 255)
                    *out++ = v;
                else
                    ret = 0x10f;
                break;
            }
            case 25:
                n = len;
                if (len + 1 > max)
                    ret = 0x10e;
                else
                    StarRec_PAL_strcpy(out, token);
                break;
            case 18:
                n = len / 2;
                if (len != n * 2)
                    ret = 0x110;
                else if (n > max)
                    ret = 0x10e;
                else {
                    char *d = out;
                    const char *q = token;

                    pair[2] = 0;
                    while (*q != 0) {
                        StarRec_PAL_strncpy(pair, q, 2);
                        q += 2;
                        *d++ = hex_parse(pair);
                        out = d;
                    }
                }
                break;
            case 19: {
                int *v = (int *)out;

                if (StarRec_PAL_strcmp(token, nameOn) == 0)
                    *v++ = 2;
                else if (StarRec_PAL_strcmp(token, nameOff) == 0)
                    *v++ = 1;
                else if (StarRec_PAL_strcmp(token, nameDisabled) == 0)
                    *v++ = 3;
                else
                    ret = 0x10f;
                out = (char *)v;
                break;
            }
            case 20: {
                int *v = (int *)out;

                if (StarRec_PAL_strcmp(token, nameHandsFree) == 0)
                    *v++ = 1;
                else if (StarRec_PAL_strcmp(token, nameVoiceRecog) == 0)
                    *v++ = 2;
                else if (StarRec_PAL_strcmp(token, namePassThrough) == 0)
                    *v++ = 4;
                else if (StarRec_PAL_strcmp(token, namePassThroughHF) == 0)
                    *v++ = 5;
                else if (StarRec_PAL_strcmp(token, namePassThroughVR) == 0)
                    *v++ = 6;
                else
                    ret = 0x10f;
                out = (char *)v;
                break;
            }
            case 26: {
                int *v = (int *)out;

                if (StarRec_PAL_strcmp(token, nameAgileMix) == 0)
                    *v++ = 1;
                else if (StarRec_PAL_strcmp(token, nameStickyMix) == 0)
                    *v++ = 2;
                else if (StarRec_PAL_strcmp(token, nameFixedMix) == 0)
                    *v++ = 3;
                else
                    ret = 0x10f;
                out = (char *)v;
                break;
            }
            case 27: {
                int *v = (int *)out;

                if (StarRec_PAL_strcmp(token, nameSingleChannel) == 0)
                    *v++ = 1;
                else if (StarRec_PAL_strcmp(token, nameMultiChannel) == 0)
                    *v++ = 2;
                else if (StarRec_PAL_strcmp(token, nameCombined) == 0)
                    *v++ = 3;
                else
                    ret = 0x10f;
                out = (char *)v;
                break;
            }
            case 28: {
                int *v = (int *)out;

                if (StarRec_PAL_strcmp(token, nameHardLimit) == 0)
                    *v++ = 1;
                else if (StarRec_PAL_strcmp(token, nameLookAheadLimit) == 0)
                    *v++ = 2;
                else
                    ret = 0x10f;
                out = (char *)v;
                break;
            }
            case 30: {
                int *v = (int *)out;

                if (StarRec_PAL_strcmp(token, nameHFETime) == 0)
                    *v++ = 2;
                else if (StarRec_PAL_strcmp(token, nameHFEFreq) == 0)
                    *v++ = 1;
                else
                    ret = 0x10f;
                out = (char *)v;
                break;
            }
            case 31: {
                int *v = (int *)out;

                if (StarRec_PAL_strcmp(token, nameGainOnly) == 0)
                    *v++ = 1;
                else if (StarRec_PAL_strcmp(token, nameGainAndShape) == 0)
                    *v++ = 2;
                else
                    ret = 0x10f;
                out = (char *)v;
                break;
            }
            case 23: {
                int *v = (int *)out;

                if (StarRec_PAL_strcmp(token, nameMethodB) == 0)
                    *v++ = 1;
                else if (StarRec_PAL_strcmp(token, nameMethodCc) == 0)
                    *v++ = 2;
                else
                    ret = 0x10f;
                out = (char *)v;
                break;
            }
            case 22: {
                int *v = (int *)out;

                if (StarRec_PAL_strcmp(token, nameDelaySumBeam) == 0)
                    *v++ = 1;
                else if (StarRec_PAL_strcmp(token, nameFilterSumBeam) == 0)
                    *v++ = 2;
                else if (StarRec_PAL_strcmp(token, nameAdaptiveBeam1) == 0)
                    *v++ = 3;
                else if (StarRec_PAL_strcmp(token, nameAdaptiveBeam2) == 0)
                    *v++ = 4;
                else if (StarRec_PAL_strcmp(token, nameDualMicFix) == 0)
                    *v++ = 5;
                else if (StarRec_PAL_strcmp(token, nameDualMicAdapt1) == 0)
                    *v++ = 6;
                else
                    ret = 0x10f;
                out = (char *)v;
                break;
            }
            case 21: {
                int *v = (int *)out;

                if (StarRec_PAL_strcmp(token, nameAcousticEchoPos1) == 0)
                    *v++ = 1;
                else if (StarRec_PAL_strcmp(token, nameAcousticEchoPos2) == 0)
                    *v++ = 2;
                else
                    ret = 0x10f;
                out = (char *)v;
                break;
            }
            case 29: {
                int *v = (int *)out;

                if (n == 1)
                    *v = 0;
                if (StarRec_PAL_strcmp(token, nameNoInput) == 0)
                    *v |= 1;
                else if (StarRec_PAL_strcmp(token, nameInput0) == 0)
                    *v |= 2;
                else if (StarRec_PAL_strcmp(token, nameInput1) == 0)
                    *v |= 4;
                else if (StarRec_PAL_strcmp(token, nameInput2) == 0)
                    *v |= 8;
                else if (StarRec_PAL_strcmp(token, nameInput3) == 0)
                    *v |= 16;
                else
                    ret = 0x10f;
                out = (char *)v;
                break;
            }
            default:
                ret = 0x117;
                break;
            }
        }
        if (ret != 0)
            break;
    }
    if (elem == 9) {
        max /= 2;
        n /= 2;
        if (!real) {
            ret = 0x110;
            n++;
        }
    }
    if (elem == 29)
        n = 1;
    *size = n * table_lookup(elem);
    if (ret == 0 && buf == 0)
        ret = 0x119a;
    if (ret == 0 && n > max)
        ret = 0x10e;
    if (count != 0)
        *count = n;
    return ret;
}
