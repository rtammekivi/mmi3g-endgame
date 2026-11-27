/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"
#include "cvc.h"

extern struct cvc_req btmgr_cmdReq __asm__("d_083c0ca0");

void btmgr_onConnEvent(struct cvc_req *r) __asm__("FUN_082011e4");

int bt_hciCommand(int opcode, unsigned char len, unsigned char *buf, unsigned char flag) __asm__("FUN_082029ac");

int bt_hciCommand(int opcode, unsigned char len, unsigned char *buf, unsigned char flag)
{
    int ret = 0;

    if (btmgr.busy != 0)
        return 2;
    if (btmgr_pending > 0)
        ret = 5;
    else {
        btmgr_pending++;
        btmgr_cmdReq.cb = btmgr_onConnEvent;
        btmgr_cmdReq.opcode = opcode;
        btmgr_cmdReq.len = len;
        btmgr_cmdReq.buf = buf;
        btmgr_cmdReq.f28 = flag;
        if (bt_hciCmdSubmitPlain(&btmgr_cmdReq) != 2) {
            ret = 5;
            btmgr_pending--;
        }
    }
    return ret;
}
