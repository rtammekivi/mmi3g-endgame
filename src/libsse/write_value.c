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
extern const unsigned short g_widths[] __asm__("d_0003b208") __attribute__((visibility("hidden")));
extern const char g_space[] __asm__("d_0003b254") __attribute__((visibility("hidden")));
extern const char g_unknown[] __asm__("d_0003b258") __attribute__((visibility("hidden")));
extern const char g_bar[] __asm__("d_0003b260") __attribute__((visibility("hidden")));
extern char *StarRec_PAL_strcat(char *dst, const char *src);
extern char *StarRec_PAL_strcpy(char *dst, const char *src);
extern unsigned int StarRec_PAL_strlen(const char *s);
extern char *int_to_text(char *out, unsigned int value, int is_signed);
extern char *byte_to_hex(char *out, unsigned char value);
extern void format_list(const void *o, unsigned short flag, char *buf);

typedef struct {
    int a, b;
    short c, d;
} Pair;

#define PUT \
    len = StarRec_PAL_strlen(buf); \
    if (dst != 0 && len <= cap) \
        StarRec_PAL_strcpy(dst, buf);
#define JOIN \
    if (dst != 0 && len <= cap) { \
        StarRec_PAL_strcat(dst, g_space); \
        StarRec_PAL_strcat(dst, buf); \
    }
#define LIST(T, S) \
    int_to_text(buf, *(const T *)data, S); \
    PUT \
    for (i = 1; i < n; i++) { \
        int_to_text(buf, ((const T *)data)[i], S); \
        len += StarRec_PAL_strlen(buf) + 1; \
        JOIN \
    }
#define FLAG(bit, name) \
    if (v & bit) { \
        if (StarRec_PAL_strlen(buf) != 0) \
            StarRec_PAL_strcat(buf, g_bar); \
        StarRec_PAL_strcat(buf, name); \
    }

int write_value(const void *data, int type, int n, char *dst, int *plen, unsigned short flag)
{
    char buf[128];
    int ret = 0;
    int cap;
    int len = 0;
    const char *text = 0;
    int i;

    if (data == 0 || plen == 0)
        return 0x101;
    if (dst == 0) {
        if (type == 18)
            *plen = n * 2 + 1;
        else if (type == 25)
            *plen = n;
        else if (type <= 31)
            *plen = n * (g_widths[type] + 1);
        else
            *plen = 0;
        return 0x119a;
    }
    cap = *plen - 1;
    if (dst != 0 && cap >= 0)
        *dst = 0;
    switch (type) {
    case 0:
        LIST(signed char, 1)
        break;
    case 1:
        LIST(unsigned char, 0)
        break;
    case 2:
        LIST(short, 1)
        break;
    case 3:
        LIST(unsigned short, 0)
        break;
    case 4:
        LIST(int, 1)
        break;
    case 5:
        LIST(unsigned int, 0)
        break;
    case 15:
        format_list(data, flag, buf);
        PUT
        break;
    case 16: {
        const Pair *const p = data;

        int_to_text(buf, p->a, 0);
        StarRec_PAL_strcat(buf, g_space);
        int_to_text(buf + StarRec_PAL_strlen(buf), p->b, 0);
        StarRec_PAL_strcat(buf, g_space);
        int_to_text(buf + StarRec_PAL_strlen(buf), p->c, 1);
        StarRec_PAL_strcat(buf, g_space);
        int_to_text(buf + StarRec_PAL_strlen(buf), p->d, 1);
        PUT
        break;
    }
    case 17:
        byte_to_hex(buf, *(const unsigned char *)data);
        PUT
        for (i = 1; i < n; i++) {
            byte_to_hex(buf, ((const unsigned char *)data)[i]);
            len += StarRec_PAL_strlen(buf) + 1;
            JOIN
        }
        break;
    case 18:
        len = n * 2;
        if (dst != 0 && len <= cap) {
            const unsigned char *src = data;
            char *p = dst;
            int k;

            for (k = 0; k < n; k++) {
                byte_to_hex(p, src[k]);
                p += 2;
            }
        }
        break;
    case 25:
        len = n - 1;
        if (dst != 0 && len <= cap) {
            StarRec_PAL_strncpy(dst, data, len);
            dst[len] = 0;
        }
        break;
    case 19:
        switch (*(const unsigned *)data) {
        case 2:
            text = nameOn;
            break;
        case 1:
            text = nameOff;
            break;
        case 3:
            text = nameDisabled;
            break;
        default:
            text = g_unknown;
        }
        break;
    case 20:
        switch (*(const unsigned *)data) {
        case 1:
            text = nameHandsFree;
            break;
        case 2:
            text = nameVoiceRecog;
            break;
        case 4:
            text = namePassThrough;
            break;
        case 5:
            text = namePassThroughHF;
            break;
        case 6:
            text = namePassThroughVR;
            break;
        default:
            text = g_unknown;
        }
        break;
    case 21:
        switch (*(const unsigned *)data) {
        case 1:
            text = nameAcousticEchoPos1;
            break;
        case 2:
            text = nameAcousticEchoPos2;
            break;
        default:
            text = g_unknown;
        }
        break;
    case 22:
        switch (*(const unsigned *)data) {
        case 1:
            text = nameDelaySumBeam;
            break;
        case 2:
            text = nameFilterSumBeam;
            break;
        case 3:
            text = nameAdaptiveBeam1;
            break;
        case 4:
            text = nameAdaptiveBeam2;
            break;
        case 5:
            text = nameDualMicFix;
            break;
        case 6:
            text = nameDualMicAdapt1;
            break;
        default:
            text = g_unknown;
        }
        break;
    case 23:
        switch (*(const unsigned *)data) {
        case 1:
            text = nameMethodB;
            break;
        case 2:
            text = nameMethodCc;
            break;
        default:
            text = g_unknown;
        }
        break;
    case 26:
        switch (*(const unsigned *)data) {
        case 2:
            text = nameStickyMix;
            break;
        case 1:
            text = nameAgileMix;
            break;
        case 3:
            text = nameFixedMix;
            break;
        default:
            text = g_unknown;
        }
        break;
    case 27:
        switch (*(const unsigned *)data) {
        case 1:
            text = nameSingleChannel;
            break;
        case 2:
            text = nameMultiChannel;
            break;
        case 3:
            text = nameCombined;
            break;
        default:
            text = g_unknown;
        }
        break;
    case 28:
        switch (*(const unsigned *)data) {
        case 1:
            text = nameHardLimit;
            break;
        case 2:
            text = nameLookAheadLimit;
            break;
        default:
            text = g_unknown;
        }
        break;
    case 30:
        switch (*(const unsigned *)data) {
        case 1:
            text = nameHFEFreq;
            break;
        case 2:
            text = nameHFETime;
            break;
        default:
            text = g_unknown;
        }
        break;
    case 31:
        switch (*(const unsigned *)data) {
        case 1:
            text = nameGainOnly;
            break;
        case 2:
            text = nameGainAndShape;
            break;
        default:
            text = g_unknown;
        }
        break;
    case 24:
        text = g_unknown;
        break;
    case 29: {
        const int v = *(const int *)data;

        if (v == 0)
            text = g_unknown;
        else if (v == 1)
            text = nameNoInput;
        else {
            buf[0] = 0;
            if (v & 2)
                StarRec_PAL_strcat(buf, nameInput0);
            FLAG(4, nameInput1)
            FLAG(8, nameInput2)
            FLAG(16, nameInput3)
            PUT
        }
        break;
    }
    default:
        ret = 0x117;
    }
    if (text != 0) {
        len = StarRec_PAL_strlen(text);
        if (dst != 0 && len <= cap)
            StarRec_PAL_strcpy(dst, text);
    }
    if (ret == 0) {
        if (len > cap)
            ret = 0x10e;
        *plen = len + 1;
    }
    return ret;
}
