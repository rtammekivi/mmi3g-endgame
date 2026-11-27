/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "cvc.h"

extern struct cvc_req cvc_command_req __asm__("d_083c0b70");
extern unsigned char cvc_command_buf[] __asm__("d_083b6ed0");

int cvc_command(struct cvc_dev *dev, unsigned int cmd) __asm__("FUN_08200874");

int cvc_command(struct cvc_dev *dev, unsigned int cmd)
{
    int ret = 4;

    if (dev != 0 && dev == dev->self) {
        if (cmd <= 15) {
            cvc_command_buf[8] = cmd;
            cvc_command_buf[7] = 15;
            cvc_command_req.buf = cvc_command_buf;
            cvc_command_req.cb = cvc_cmdDone;
            cvc_command_req.opcode = 0xfc00;
            cvc_command_req.len = 9;
            cvc_command_req.f28 = 0xff;
            ret = bt_hciCmdSubmitPlain(&cvc_command_req) == 2 ? 2 : 1;
        }
    }
    return ret;
}
