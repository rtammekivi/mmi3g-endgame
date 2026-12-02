/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"
#include "btlink.h"

struct btmgr_reg;

struct btmgr_regMsg {
    unsigned char type;
    unsigned char sub;
    char pad2[2];
    struct btmgr_reg *reg;
    struct btmgr_lnk *lnk;
    char pad0c[20];
};

struct btmgr_reg {
    char pad0[8];
    void (*cb)(struct btmgr_regMsg *msg);
};

struct btmgr_lnk {
    char pad0[0x4c];
    struct btmgr_reg *reg;
};

struct btmgr_lnk *bt_lnkByAddr(struct bt_addr *addr) __asm__("FUN_081edfe8");
unsigned int obex_linkRelease(struct btmgr_reg *p, struct btmgr_lnk *lnk, int reason, int flag) __asm__("FUN_081f0674");
int bt_lnkRegDrop(struct btmgr_reg *r, struct btmgr_lnk *l) __asm__("FUN_081f077c");
char *bt_addr2str(const void *addr, char *buf) __asm__("FUN_081e98cc");

int btmgr_disconnect(const char *addr, unsigned int reason, int flag) __asm__("FUN_082024e8");

int btmgr_disconnect(const char *addr, unsigned int reason, int flag)
{
    int ret = 0;
    int rc = 19;
    struct bt_addr a;
    struct btmgr_event ev;
    char str[20];
    struct btmgr_regMsg msg;
    struct btmgr_lnk *lnk;
    struct btmgr_reg *reg;
    int i;

    if (btmgr.busy != 0)
        return 2;
    if (addr == 0)
        return 3;
    a = bt_str2addr(addr);
    switch (reason) {
    case 5:
        rc = 5;
        break;
    case 19:
        break;
    case 20:
        rc = 20;
        break;
    case 21:
        rc = 21;
        break;
    case 26:
        rc = 26;
        break;
    case 41:
        rc = 41;
        break;
    default:
        ret = 3;
        break;
    }
    if (ret == 0) {
        lnk = bt_lnkByAddr(&a);
        switch (obex_linkRelease(flag != 0 ? 0 : (struct btmgr_reg *)(btmgr.pad0 + 16), lnk, rc, flag)) {
        case 0:
        case 1:
            ev.type = 17;
            ev.f4 = 22;
            ev.f8 = 0;
            ev.fc = (int)bt_addr2str(&a, str);
            for (i = 0; i < btmgr.nlisteners; i++)
                btmgr.listener[i](&ev, btmgr.listenerCtx[i]);
            break;
        case 18:
            ret = 5;
            break;
        case 19:
            reg = (struct btmgr_reg *)(btmgr.pad0 + 16);
            if (flag != 0)
                reg = lnk->reg;
            __asm__ volatile ("" : : "r" (reg));
            if (bt_lnkRegDrop(reg, lnk) != 0)
                ret = 5;
            else {
                msg.type = 7;
                msg.sub = 2;
                msg.lnk = lnk;
                msg.reg = reg;
                reg->cb(&msg);
            }
            break;
        }
    }
    return ret;
}
