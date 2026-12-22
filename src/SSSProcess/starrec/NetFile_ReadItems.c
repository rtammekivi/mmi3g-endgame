/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

int NetFile_ReadItems(int fd, void *file, int size, void *data, int count)
{
    int n;

    switch (size) {
    case 1:
        n = read_ni1(fd, data, count);
        break;
    case 2:
        n = read_ni2p(fd, file, data, count);
        break;
    case 4:
        n = read_ni4p(fd, file, data, count);
        break;
    case 40:
        n = read_nr4p(fd, file, data, count);
        break;
    default:
        return 0xd3c1;
    }
    if (n != count)
        return 0xd305;
    return 0;
}
