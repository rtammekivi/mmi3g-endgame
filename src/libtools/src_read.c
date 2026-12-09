#include "src_types.h"

extern int field_value(void *o, int type, void *out);
extern int q_put(void *q, void *data, unsigned int count, unsigned int *out) __asm__("FUN_00024e44");

int StarRec_SRC_Read_getParam(SRC *h, int param, int *out)
{
    int rc = 0x10003;

    if (out != 0) {
        rc = 0x18002;
        if (h != 0) {
            rc = 0;
            if (param == 5)
                *out = h->f24;
            else if (param == 6)
                *out = h->f28;
            else
                rc = field_value(h, param, out);
        }
    }
    return rc;
}

void StarRec_SRC_Read_putData(SRC *h, void *data, unsigned int count, unsigned int *out)
{
    unsigned int n = 0;

    q_put(h->q.q12, data, count, &n);
    if (n < count) {
        h->f60++;
        h->q.f0 += count - n;
    }
    *out = n;
}
