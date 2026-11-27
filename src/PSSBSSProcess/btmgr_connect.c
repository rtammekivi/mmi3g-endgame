/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"
#include "btlink.h"

char *bt_devFindInfo(const char *addr) __asm__("FUN_081e0958");
int obex_linkOpen(void *p, struct bt_addr *peer, char *info, int *link) __asm__("FUN_081f0514");
char *bt_addr2str(const void *addr, char *buf) __asm__("FUN_081e98cc");

int btmgr_connect(const char *addr) __asm__("FUN_08202404");

int btmgr_connect(const char *addr)
{
    int ret = 0;
    struct bt_addr a;
    struct btmgr_event ev;
    char str[20];
    int link = 0;
    int i;

    if (btmgr.busy != 0)
        return 2;
    if (addr == 0)
        return 3;
    a = bt_str2addr(addr);
    switch (obex_linkOpen(btmgr.pad0 + 16, &a, bt_devFindInfo(addr), &link)) {
    case 0:
        ev.type = 16;
        ev.f4 = (int)bt_addr2str(&a, str);
        for (i = 0; i < btmgr.nlisteners; i++)
            btmgr.listener[i](&ev, btmgr.listenerCtx[i]);
        break;
    case 19:
        ret = 2;
        break;
    case 1:
    case 12:
    case 20:
    case 22:
        ret = 5;
        break;
    }
    return ret;
}
