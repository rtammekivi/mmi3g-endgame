/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

extern short phoneCodes[] __asm__("d_08179b24");
extern unsigned char phonePairs[] __asm__("d_08179afc");
extern char phoneError[] __asm__("d_08180ac8");

char *StarRec_PAL_strncpy(char *dst, const char *src, int n);

static __inline__ int GetPair(const char *text)
{
    return text[0] * 256 + text[1];
}

int StarRecPhone_Parse(const char *text, int *len)
{
    int n = 0;
    short code;
    short i;
    int index;

    if (text[0] == '[') {
        if (text[2] == ']') {
            n = 3;
            code = text[1];
        } else if (text[3] == ']') {
            n = 4;
            code = text[1] * 256 + text[2];
        } else {
            do {
                phoneError[n] = text[n];
                if (text[n] == 0)
                    break;
            } while (text[n++] != ']' && n < 7);
            *len = n;
            phoneError[n] = 0;
            return -1;
        }
        *len = n;
        for (i = 1; i < 32; i++) {
            if (phoneCodes[i] == code)
                return i;
        }
    } else if (text[0] == '=' || text[1] == ':' || text[1] == '~') {
        short pair;

        n = 2;
        *len = n;
        pair = GetPair(text);
        for (i = 0; i < 37; i++) {
            if (phoneCodes[index = phonePairs[i]] == pair)
                return index;
        }
    } else if (text[1] == '\\') {
        n = 2;
        *len = n;
        code = GetPair(text);
        i = text[0] | 0x80;
        if (phoneCodes[i] == code)
            return i;
    } else {
        n = 1;
        *len = n;
        if (phoneCodes[(unsigned char)text[0]] == text[0])
            return (unsigned char)text[0];
        if (text[0] == '#')
            return 1;
    }
    StarRec_PAL_strncpy(phoneError, text, n);
    phoneError[n] = 0;
    return -1;
}
