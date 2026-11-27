/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "cvc.h"

extern struct cvc_req cvc_setMode_req __asm__("d_083c0bac");
extern unsigned char cvc_setMode_buf[] __asm__("d_083b6ec4");

int cvc_setMode(struct cvc_dev *dev, unsigned int mode) __asm__("FUN_082008e0");

int cvc_setMode(struct cvc_dev *dev, unsigned int mode)
{
    int ret = 4;

    if (dev != 0 && dev == dev->self) {
        cvc_setMode_buf[7] = mode;
        cvc_setMode_req.buf = cvc_setMode_buf;
        cvc_setMode_req.cb = cvc_cmdDone;
        cvc_setMode_req.opcode = 0xfc00;
        cvc_setMode_req.len = 9;
        cvc_setMode_req.f28 = 0xff;
        ret = bt_hciCmdSubmitPlain(&cvc_setMode_req) == 2 ? 2 : 1;
    }
    return ret;
}
