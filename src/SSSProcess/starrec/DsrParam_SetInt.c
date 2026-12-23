/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

extern char s_0815f18c[];

void DsrF_ReportParam(int handle, int param, const char *text) __asm__("FUN_080a9100");
int DsrParam_SetInt(int value, int min, int max, void *dst, unsigned int size, int handle, int no) __asm__("FUN_080a9ad8");

int DsrParam_SetInt(int value, int min, int max, void *dst, unsigned int size, int handle, int no)
{
    int ret = 0;

    if (value >= min && value <= max) {
        switch (size) {
        case 4:
            *(int *)dst = value;
            break;
        case 2:
            *(short *)dst = value;
            break;
        case 1:
            *(char *)dst = value;
            break;
        }
    } else {
        ret = 5;
        DsrF_ReportParam(handle, no, s_0815f18c);
    }
    return ret;
}
