/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08165208[], s_08165210[], s_0816521c[], s_08165228[], s_0816522c[];

int Tag_GetAttribute(const char *text, int size, int *id)
{
    int ret = 0;

    if (text == 0 || id == 0) {
        ret = 1;
    } else if (size == 0) {
        ret = 1;
    } else if (StarRec_PAL_strncmp(text, s_08165208, size) == 0) {
        *id = 1;
    } else if (StarRec_PAL_strncmp(text, s_08165210, size) == 0) {
        *id = 2;
    } else if (StarRec_PAL_strncmp(text, s_0816521c, size) == 0) {
        *id = 3;
    } else if (StarRec_PAL_strncmp(text, s_08165228, size) == 0) {
        *id = 5;
    } else if (StarRec_PAL_strncmp(text, s_0816522c, size) == 0) {
        *id = 4;
    } else {
        *id = 0;
    }
    return ret;
}

