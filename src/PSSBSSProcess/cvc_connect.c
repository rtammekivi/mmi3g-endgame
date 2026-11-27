/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "cvc.h"

extern struct cvc_req cvc_connect_req __asm__("d_083c0af8");
extern unsigned char cvc_connect_buf[] __asm__("d_083b6ee4");

int cvc_connect(struct cvc_dev *dev, unsigned short sco, int a2, int a3, int a4, int a5, int mode) __asm__("FUN_0820079c");

int cvc_connect(struct cvc_dev *dev, unsigned short sco, int a2, int a3, int a4, int a5, int mode)
{
    int ret;

    if (dev == 0)
        ret = 4;
    else if (dev != dev->self)
        ret = 4;
    else {
        cvc_connect_buf[7] = sco;
        cvc_connect_buf[8] = sco >> 8;
        if (mode == 1)
            cvc_connect_buf[15] = mode;
        else if (mode == 2)
            cvc_connect_buf[15] = mode;
        cvc_connect_req.buf = cvc_connect_buf;
        cvc_connect_req.cb = cvc_cmdDone;
        cvc_connect_req.opcode = 0xfc00;
        cvc_connect_req.len = 17;
        cvc_connect_req.f28 = 0xff;
        ret = bt_hciCmdSubmitPlain(&cvc_connect_req) == 2 ? 2 : 1;
    }
    return ret;
}


