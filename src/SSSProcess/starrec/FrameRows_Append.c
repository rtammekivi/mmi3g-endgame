/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

struct FrameRows {
    int count;
    int cap;
    int f8;
    int width;
    unsigned char *lengths;
    short *keys;
    int *values;
};

int FrameRows_Append(struct FrameRows *rows, int count, const short *keys, const int *values) __asm__("FUN_0810f08c");

int FrameRows_Append(struct FrameRows *rows, int count, const short *keys, const int *values)
{
    int row = rows->count;
    int width;
    int ret = 0xa982;
    short *key;
    int *value;
    int i;

    if (row < rows->cap) {
        width = rows->width;
        if (count > width)
            count = width;
        rows->lengths[row] = count;
        key = rows->keys + row * width;
        value = rows->values + row * width;
        for (i = 0; i < count; i++) {
            key[i] = keys[i];
            value[i] = values[i];
        }
        for (; i < width; i++) {
            key[i] = 0;
            value[i] = 4095;
        }
        rows->count++;
        ret = 0;
    }
    return ret;
}
