/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "crdser.h"

int crdser_setSniff(int mode, unsigned int intv) __asm__("FUN_08212068");

int crdser_setSniff(int mode, unsigned int intv)
{
    unsigned char m;
    int ret = 0;

    if ((intv & 1) || intv <= 1 || intv > 0xfffe || intv <= 8)
        goto bad;
    *(unsigned short *)&crdser_cfg = intv;
    crdser_cfg.sniff.mode = 0;
    switch (mode) {
    case 3: m = 1; break;
    case 1: m = 2; break;
    case 2: m = 3; break;
    case 0: m = 0; break;
    default: goto bad;
    }
    crdser_cfg.sniff.mode = m;
    goto out;
bad:
    ret = 5;
out:
    return ret;
}
