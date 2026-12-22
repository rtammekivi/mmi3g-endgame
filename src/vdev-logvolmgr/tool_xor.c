#include "tool.h"

int tool_xor(unsigned char *data, const unsigned char *mask, int size)
{
    int ret = 0;

    if (data == NULL || mask == NULL)
        return ret;
    do {
        *data = *data ^ *mask++;
        data++;
    } while (--size > 0);
    ret = size;
    return ret;
}
