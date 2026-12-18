/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpdev.h"

struct a2dp_dev {
    int state;
    int pad[3];
    char addr[18];
};

int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");

struct a2dp_dev *a2dp_findByAddr(const char *key, void *list) __asm__("FUN_081d86c0");

struct a2dp_dev *a2dp_findByAddr(const char *key, void *list)
{
    struct a2dp_dev *dev = 0;
    int i = 0;
    int found = 0;
    int len;
    int mismatch;

    if (key) {
        len = StarRec_PAL_strlen(key);
        if (StarRec_LL_getFirst(list, &dev) == 0) {
            do {
                if (dev->state == 1 && len == StarRec_PAL_strlen(dev->addr)) {
                    mismatch = 0;
                    for (i = 0; i < len; i++) {
                        if (mismatch)
                            continue;
                        if ((unsigned)((key[i] & 0xdf) - 'A') <= 5 && (key[i] & 0xdf) == (dev->addr[i] & 0xdf))
                            continue;
                        if ((unsigned char)(key[i] - '0') <= 9 && key[i] == dev->addr[i])
                            continue;
                        if (key[i] != ':' || dev->addr[i] != ':') {
                            mismatch = 1;
                            break;
                        }
                    }
                    if (!mismatch)
                        found = 1;
                }
            } while ((StarRec_LL_getNext(list, &dev) == 0) & !found);
        }
    }
    if (found != 1)
        dev = 0;
    return dev;
}
