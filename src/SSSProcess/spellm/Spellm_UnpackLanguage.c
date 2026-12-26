/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

extern const char s_08162400[], s_08162408[], s_08162410[], s_08162418[], s_08162420[], s_08162428[], s_08162430[], s_08162438[], s_08162440[];

#define COPY4(s) \
    do { \
        const char *p = (s); \
        text[0] = p[0]; \
        text[1] = p[1]; \
        text[3] = p[2]; \
        text[4] = p[3]; \
    } while (0)

int Spellm_UnpackLanguage(unsigned int id, int *text, int *version, int *variant)
{
    int i;
    int n;
    int value;
    unsigned int rest = id;

    text[2] = text[3] = '_';
    text[5] = text[6] = 0;
    *version = *variant = 0;
    if (id == 1)
        COPY4(s_08162400);
    else if (id == 2)
        COPY4(s_08162408);
    else if (id == 4)
        COPY4(s_08162410);
    else if (id == 8)
        COPY4(s_08162418);
    else if (id == 16)
        COPY4(s_08162420);
    else if (id == 32)
        COPY4(s_08162428);
    else if (id == 64)
        COPY4(s_08162430);
    else if (id == 128)
        COPY4(s_08162438);
    else if (id == 512)
        COPY4(s_08162440);
    else {
        unsigned int tag = id & 0xc0000000;

        if (tag == 0) {
            *version = id >> 24;
            *variant = id >> 20 & 15;
            for (i = 0; i < 4; i++) {
                value = rest & 31;
                if (value < 1 || value > 26)
                    return 3;
                if (i < 2)
                    text[4 - i] = value + 'A' - 1;
                else
                    text[3 - i] = value + 'a' - 1;
                rest >>= 5;
            }
        } else if (tag == 0x40000000) {
            int v = rest & 0xffffff;

            *version = rest >> 27 & 7;
            *variant = rest >> 24 & 7;
            for (i = 4; i >= 0; i--) {
                text[i] = v % 27;
                v /= 27;
            }
            if (v != 0)
                return 5;
            n = 0;
            for (i = 0; i < 5; i++) {
                if ((text[n] = text[i]) != 0)
                    n++;
            }
            if (n < 4)
                return 5;
            for (i = 0; i < n; i++) {
                int c = text[i] + 'a' - 1;

                if (i >= n - 2)
                    c -= 32;
                text[i] = c;
            }
            text[n + 1] = 0;
            text[n] = text[n - 1];
            text[n - 1] = text[n - 2];
            text[n - 2] = '_';
        } else {
            return 5;
        }
    }
    return 0;
}
