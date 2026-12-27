/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

#define BYTE(p, i) ((unsigned char)(p)[i])
#define READ_INT(value, p)                                                                       \
    do {                                                                                         \
        value = BYTE(p, 0) + (BYTE(p, 1) << 8) + (BYTE(p, 2) << 16) + (BYTE(p, 3) << 24);        \
        p += 4;                                                                                  \
    } while (0)

int StarRec_Crc32Calc(const void *data, int size);
int Spellm_Load(struct Spellm *spellm, const char *data, int offset) __asm__("FUN_080d5784");
int Spellm_LoadData(struct Spellm *spellm, const char *data, int size) __asm__("FUN_080d90fc");

int Spellm_LoadData(struct Spellm *spellm, const char *data, int size)
{
    const char *p;
    const char *start;
    int info[8];
    unsigned char low;
    char high;
    int type;
    int value;
    int offset;
    int crc;
    int num;
    int ret;
    int i;

    if (spellm == 0)
        return 1;
    ret = Spellm_CheckReady(spellm);
    if (ret != 0)
        return ret;
    if (data == 0)
        return 3;
    if (size != 0)
        return 3;
    p = data;
    if (*p++ != 'S')
        return 3;
    if (*p++ != 'P')
        return 3;
    if (*p++ != 'M')
        return 3;
    if (*p++ != 'C')
        return 3;
    if (*p++ != 'V')
        return 3;
    if (*p++ != 2)
        return 3;
    low = (unsigned char)*p++;
    high = (unsigned char)*p++;
    if (high != 0)
        return 3;
    if (low > 1)
        return 3;
    READ_INT(value, p);
    if (value != 1)
        return 3;
    READ_INT(value, p);
    if (value != 1)
        return 3;
    READ_INT(value, p);
    if (value != 76)
        return 3;
    READ_INT(value, p);
    if (value != 76)
        return 3;
    crc = StarRec_Crc32Calc(data, p - data);
    READ_INT(value, p);
    if (value != crc)
        return 3;
    start = p;
    p += 4;
    READ_INT(num, p);
    for (i = 0; i < num * 8; p++, i++)
        ;
    p += 4;
    READ_INT(type, p);
    if (type != 1 && type != 2)
        return 3;
    type--;
    READ_INT(value, p);
    if ((type != 0 && value != 4) || (type == 0 && value != 106))
        return 3;
    p += 4;
    READ_INT(value, p);
    if (value >= spellm->f160)
        return 3;
    p += 12;
    READ_INT(value, p);
    p += 4;
    if (value != 1 && value != 2)
        return 3;
    for (i = 0; i < 7; i++)
        {
        READ_INT(value, p);
        info[i + 1] = value;
    }
    READ_INT(value, p);
    if (value != 2)
        return 3;
    p += 4;
    READ_INT(offset, p);
    p += 4;
    if (offset != 0)
        crc = StarRec_Crc32Calc(start, p - start);
    else
        crc = StarRec_Crc32Calc(start, p - start);
    READ_INT(value, p);
    if (value != crc)
        return 3;
    return Spellm_Load(spellm, data, offset + (p - data));
}
