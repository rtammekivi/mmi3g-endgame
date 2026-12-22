/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

int StarRecFile_GetTypeSize(int type)
{
    int size = 0;

    switch (type) {
    case 1:
        size = 8;
        break;
    case 2:
    case 3:
    case 4:
    case 12:
    case 13:
    case 14:
        size = 4;
        break;
    case 5:
    case 6:
    case 15:
    case 16:
        size = 2;
        break;
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 17:
    case 18:
        size = 1;
        break;
    }
    return size;
}
