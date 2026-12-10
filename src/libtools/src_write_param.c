#include "src_types.h"

extern int field_value(void *o, int type, void *out);

int StarRec_SRC_Write_getParam(SRC *h, int param, int *out)
{
    int rc = 0x10003;

    if (out != 0) {
        rc = 0x18002;
        if (h != 0) {
            rc = 0;
            if (param == 7)
                *out = h->f24;
            else if (param == 8)
                *out = h->f28;
            else
                rc = field_value(h, param, out);
        }
    }
    return rc;
}
