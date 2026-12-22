/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

int NetFile_LoadItems(int fd, void *file, int size, void **data)
{
    int count;

    if (read_ni4p(fd, file, &count, 1) != 1)
        return 0xd305;
    *data = internStarRec_PAL_calloc(count, size);
    if (*data == 0)
        return 0xd310;
    return NetFile_ReadItems(fd, file, size, *data, count);
}
