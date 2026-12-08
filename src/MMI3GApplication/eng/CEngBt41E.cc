/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

int g0892a6b8(char *, int) __asm__("FUN_08063eb0");

void f0892a6b8(int, char *list, unsigned *flags) __asm__("FUN_0892a6b8");
void f0892a6b8(int, char *list, unsigned *flags)
{
    *flags = 0;
    for (int i = 0; i < *(int *)list; i++) {
        if (i <= 35) {
            char *e = (char *)g0892a6b8(list, i);
            unsigned short code = *(unsigned short *)(e + 2);
            switch (code) {
            case 0x201:
                *flags |= 0x1;
                break;
            case 0x2201:
                *flags |= 0x4;
                break;
            case 0x2202:
                *flags |= 0x8;
                break;
            case 0x2203:
                *flags |= 0x10;
                break;
            case 0x2401:
                *flags |= 0x20;
                break;
            case 0x3101:
                *flags |= 0x40;
                break;
            case 0x3401:
                *flags |= 0x80;
                break;
            case 0x4001:
                *flags |= 0x100;
                break;
            case 0x4101:
                *flags |= 0x200;
                break;
            case 0x4201:
                *flags |= 0x400;
                break;
            case 0x4301:
                *flags |= 0x800;
                break;
            case 0x4401:
                *flags |= 0x1000;
                break;
            case 0xc201:
                *flags |= 0x2000;
                break;
            case 0xc401:
                *flags |= 0x4000;
                break;
            case 0xc901:
                *flags |= 0x8000;
                break;
            case 0xca01:
                *flags |= 0x10000;
                break;
            default:
                if ((*(unsigned short *)(e + 2) >> 8) == 5)
                    *flags |= 0x2;
                break;
            }
        }
    }
}
