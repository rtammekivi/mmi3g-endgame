#include "scp.h"

typedef struct CbData {
    void *cb;
    int a[6];
    int set;
} CbData;

typedef struct CbChan {
    int a[4];
    CbData *d;
} CbChan;

int sCbChan_SetCb(CbChan *c, void *cb) __asm__("FUN_00011b0c");

int sCbChan_SetCb(CbChan *c, void *cb)
{
    int ret = 0;
    CbData *d;

    if (c == NULL) {
        ret = 2;
    } else {
        d = c->d;
        if (d == NULL || cb == NULL) {
            ret = 2;
        } else if (d->set != 0) {
            ret = 4;
        } else {
            d->cb = cb;
            d->set = 1;
        }
    }
    return ret;
}
