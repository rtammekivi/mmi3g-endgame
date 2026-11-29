/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"
#include "cvc.h"

extern struct cvc_req btmgr_timeoutReq __asm__("d_083c0c60");
extern unsigned char btmgr_timeoutBuf[4] __asm__("d_083c0c9c");

unsigned short bt_lnkHandle(void *l) __asm__("FUN_081f1208");
int bt_hciCmdSubmitFlush(struct cvc_req *r) __asm__("FUN_081f11d0");
void btmgr_cmdDone(struct cvc_req *r) __asm__("FUN_082011d4");

int btmgr_writeSupervisionTimeout(struct btmgr_hciEvent *e) __asm__("FUN_08200fc4");

int btmgr_writeSupervisionTimeout(struct btmgr_hciEvent *e)
{
    int handle;
    unsigned char *b;

    if (btmgr.supervisionTimeout >= 0) {
        handle = bt_lnkHandle(e->link);
        b = btmgr_timeoutBuf;
        b[0] = handle;
        b[1] = (handle & 0xff00) >> 8;
        b[2] = btmgr.supervisionTimeout;
        b[3] = (btmgr.supervisionTimeout & 0xff00) >> 8;
        btmgr_timeoutReq.buf = btmgr_timeoutBuf;
        btmgr_timeoutReq.cb = btmgr_cmdDone;
        btmgr_timeoutReq.opcode = 0xc37;
        btmgr_timeoutReq.len = 4;
        btmgr_timeoutReq.f28 = 14;
        bt_hciCmdSubmitFlush(&btmgr_timeoutReq);
    }
}
