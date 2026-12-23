/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

#define BYTE(p, i) ((unsigned char)(p)[i])
#define READ_INT(value, p)                                                                       \
    do {                                                                                         \
        value = BYTE(p, 0) + (BYTE(p, 1) << 8) + (BYTE(p, 2) << 16) + (BYTE(p, 3) << 24);        \
        p += 4;                                                                                  \
    } while (0)

extern const char s_081617e0[];

int StarRec_Crc32Calc(const void *data, int size);
int Tts_Compare(const char *a, const char *b, int size) __asm__("FUN_080d1a54");
int Spellm_GetDataInfo(const char *data, int *count, unsigned int *length) __asm__("FUN_080d27b8");

int Spellm_GetDataInfo(const char *data, int *count, unsigned int *length)
{
    const char *base = data;
    unsigned char sum = 0;
    int max = 0;
    int num = 0;

    if (base == 0 || (count == 0 && length == 0))
        return 3;
    if (Tts_Compare(s_081617e0, data, 8) != 0) {
        const char *start;
        unsigned char low;
        char high;
        int value;
        int crc;
        int size;
        int total;
        int longest;
        int i;

        if (*data++ != 'S')
            return 3;
        if (*data++ != 'P')
            return 3;
        if (*data++ != 'M')
            return 3;
        if (*data++ != 'C')
            return 3;
        if (*data++ != 'V')
            return 3;
        if (*data++ != 2)
            return 3;
        low = *data++;
        high = *data++;
        if (high != 0)
            return 3;
        if (low > 1)
            return 3;
        READ_INT(value, data);
        if (value != 1)
            return 3;
        READ_INT(value, data);
        if (value != 1)
            return 3;
        READ_INT(value, data);
        if (value != 76)
            return 3;
        READ_INT(value, data);
        if (value != 76)
            return 3;
        crc = StarRec_Crc32Calc(base, data - base);
        READ_INT(value, data);
        if (value != crc)
            return 3;
        start = data;
        data += 4;
        READ_INT(size, data);
        for (i = 0; i < size * 8; i++)
            data++;
        data += 12;
        READ_INT(total, data);
        READ_INT(longest, data);
        data += 20;
        for (i = 0; i < 7; i++)
            data += 4;
        READ_INT(value, data);
        if (value != 2)
            return 3;
        data += 12;
        crc = StarRec_Crc32Calc(start, data - start);
        READ_INT(value, data);
        if (value != crc)
            return 3;
        if (count != 0)
            *count = total;
        if (length != 0)
            *length = longest;
    } else {
        int i;

        for (i = 0; i < 8; i++) {
            char c = *data++;

            if (s_081617e0[i] != c)
                return 3;
        }
        for (i = 0; i < 4; i++)
            data++;
        while ((unsigned char)*base != 0xff)
            sum += *base++;
        base++;
        if ((unsigned char)*base != sum)
            return 3;
        while ((unsigned char)*data != 0xff) {
            int len = (unsigned char)*data;
            int c;

            data += 2;
            do {
                c = (unsigned char)*data++;
                if ((c & 0xc0) != 0x80)
                    len++;
            } while (c != 0);
            if (len > max)
                max = len;
            num++;
        }
        if (count != 0)
            *count = num;
        if (length != 0)
            *length = max - 1;
    }
    return 0;
}
