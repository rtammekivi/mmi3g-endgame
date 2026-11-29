/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"
#include "btlink.h"

void *memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08047040");
char *bt_devFindInfo(const char *addr) __asm__("FUN_081e0958");
int bt_nameRequest(struct btmgr_nameReq *r) __asm__("FUN_081f03f4");
void btmgr_onNameEvent(void *ev) __asm__("FUN_082012dc");

int btmgr_nameRequest(const char *addr, void *cb, unsigned char flag) __asm__("FUN_0820270c");

int btmgr_nameRequest(const char *addr, void *cb, unsigned char flag)
{
    int ret = 0;
    struct bt_addr a;
    const char *info;

    if (btmgr.busy != 0)
        return 2;
    if (addr == 0)
        return 3;
    a = bt_str2addr(addr);
    btmgr.nameReq.q.cb = btmgr_onNameEvent;
    memcpy(btmgr.nameReq.q.addr, &a, 6);
    info = bt_devFindInfo(addr);
    if (info == 0) {
        btmgr.nameReq.q.psr = 0;
        btmgr.nameReq.q.psm = 0;
        btmgr.nameReq.q.clkoff = 0;
    } else {
        char b0 = info[0], b1 = info[1];
        __asm__ ("" : "+r" (b0), "+r" (b1));
        btmgr.nameReq.q.psr = b0;
        btmgr.nameReq.q.psm = b1;
        btmgr.nameReq.q.clkoff = *(const unsigned short *)(info + 2) | 0x8000;
    }
    if (bt_nameRequest(&btmgr.nameReq) != 2)
        ret = 5;
    else {
        btmgr.nameCb = cb;
        btmgr.nameFlag = flag;
    }
    return ret;
}
