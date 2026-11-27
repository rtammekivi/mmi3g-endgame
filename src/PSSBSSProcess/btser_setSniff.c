/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btser.h"

int btser_setSniff(int mode, unsigned int intv) __asm__("FUN_0820c05c");

int btser_setSniff(int mode, unsigned int intv)
{
    unsigned char m;
    int ret = 0;

    if ((intv & 1) || intv <= 1 || intv > 0xfffe || intv <= 8)
        goto bad;
    *(unsigned short *)&btser_cfg = intv;
    btser_cfg.sniff.mode = 0;
    switch (mode) {
    case 3: m = 1; break;
    case 1: m = 2; break;
    case 2: m = 3; break;
    case 0: m = 0; break;
    default: goto bad;
    }
    btser_cfg.sniff.mode = m;
    goto out;
bad:
    ret = 5;
out:
    return ret;
}
