/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciCmdStatus(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ec048");
void le16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea08a");
int bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int bt_aclFlushHandle(unsigned short h) __asm__("FUN_081eba18");
int bt_hciScoDiscComplete(unsigned char ev, unsigned char *p) __asm__("FUN_081f20bc");

void bt_hciScoDiscStep(unsigned char step) __asm__("FUN_081f2194");

void bt_hciScoDiscStep(unsigned char step)
{
    unsigned char ev[4];

    switch (step) {
    case 1: {
        struct bt_sco *c = bt_glob.cur;

        bt_glob.tmrCb = (void *)bt_hciCmdStatus;
        bt_glob.tmrEv = 15;
        le16_put(&bt_glob.f63, c->handle);
        bt_glob.f65 = 19;
        bt_hciSend(0x406, 3);
        return;
    }
    case 3:
        ((struct bt_sco *)bt_glob.cur)->busy = 0;
        if (bt_glob.f31) {
            struct bt_sco *c = bt_glob.cur;

            bt_aclFlushHandle(c->handle);
            bt_memcpy(ev + 1, &c->handle, 2);
            ev[3] = 2;
            bt_hciScoDiscComplete(4, ev);
        }
        break;
    }
    bt_hciClear();
}
