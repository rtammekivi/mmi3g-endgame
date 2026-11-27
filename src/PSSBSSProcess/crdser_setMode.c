/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "crdser.h"

int crdser_setMode(struct crdser *s, int mode) __asm__("FUN_082120d8");

int crdser_setMode(struct crdser *s, int mode)
{
    int ret = 0;

    if (s == 0)
        ret = 5;
    else
        switch (mode) {
        case 0:
            if (s->dev->f43 != 0) {
                if (obex_devResume(s->dev) == 2)
                    ret = 1;
                else
                    ret = 5;
            }
            break;
        case 1:
            if (s->dev->f43 != 2) {
                if (crdser_lnkSniff(s->dev, &s->sniff) == 2)
                    ret = 1;
                else
                    ret = 5;
            }
            break;
        default:
            ret = 5;
            break;
        }
    return ret;
}
