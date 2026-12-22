/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

int Tts_GetHandle(void *data, void **handle)
{
    if (data != 0 && handle != 0) {
        *handle = data;
        return 0;
    }
    return 4;
}

