#include "src_types.h"

extern int src_open(SRC **ph, SRCParams *p, int dir) __asm__("FUN_00024244");

int StarRec_SRC_Write_open(SRC **ph, SRCParams *p)
{
    int rc = 0x10003;

    if (ph != 0) {
        *ph = 0;
        if (p != 0) {
            if (p->f16 >= 2 && p->f16 <= 0x400)
                rc = 0;
            if (rc == 0) {
                if (p->f20 < 2 || p->f20 > 0x400)
                    rc = 0x10003;
            }
            if (rc == 0)
                rc = src_open(ph, p, 2);
        }
    }
    return rc;
}

int StarRec_SRC_Read_open(SRC **ph, SRCParams *p)
{
    int rc = 0x10003;

    if (ph != 0) {
        *ph = 0;
        if (p != 0) {
            if (p->f16 >= 2 && p->f16 <= 0x400)
                rc = 0;
            if (rc == 0) {
                if (p->f20 < 2 || p->f20 > 0x400)
                    rc = 0x10003;
            }
            if (rc == 0)
                rc = src_open(ph, p, 1);
        }
    }
    return rc;
}
