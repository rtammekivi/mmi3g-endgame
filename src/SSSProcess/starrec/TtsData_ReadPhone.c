/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

int TtsData_ReadPhone(struct TtsData *data, u8 **text, short *first, short *second, int *code)
{
    if (Utf8_Read(text, code) == 0)
        return 0;
    TtsData_FindPhone(data, *code, first, second);
    return 1;
}

