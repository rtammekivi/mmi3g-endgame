/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_inqReq {
    struct dl dl;
    unsigned char op;
};

extern struct bt_inqReq bt_inqReq __asm__("d_083d8dac");

void bt_hciKick(void) __asm__("FUN_081ebc34");
void bt_hciInqDone(void) __asm__("FUN_081ec208");

int bt_inqCancel(void) __asm__("FUN_081effd4");

int bt_inqCancel(void)
{
    int ret;

    if (bt_glob.hciState > 1)
        ret = 22;
    else if (bt_glob.f50 & 2)
        ret = 19;
    else if (!(bt_glob.f50 & 1))
        ret = 1;
    else if (bt_inqReq.dl.next == 0) {
        bt_glob.f50 |= 2;
        bt_inqReq.op = 16;
        dl_insertTail(&bt_glob.hq[1], &bt_inqReq.dl);
        bt_hciKick();
        ret = 2;
    } else {
        dl_unlink(&bt_inqReq.dl);
        bt_glob.f31 = 0;
        bt_hciInqDone();
        ret = 0;
    }
    return ret;
}
