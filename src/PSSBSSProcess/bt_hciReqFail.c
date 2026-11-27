/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciReq {
    struct dl dl;
    unsigned char busy;
    char pad9[3];
    void *arg;
    char pad10[0xc];
    void (*cb)(void *ev);
    char pad20[0xc];
    int done;
    char pad30[8];
    unsigned char type;
    unsigned char flags;
};

extern unsigned char d_083d8e1c;
extern unsigned char d_083d8e28;

void bt_hciScanOff(void) __asm__("FUN_081ec1d0") __attribute__((nothrow));
void bt_hciInqDone(void) __asm__("FUN_081ec208") __attribute__((nothrow));
void bt_hciReqDoneAll(struct bt_hciReq *r) __asm__("FUN_081ec764") __attribute__((nothrow));
void FUN_081eec28(struct bt_hciReq *r, int st);
void FUN_081ed708(int st);
void FUN_081f32d8(void *a, int b);
void FUN_081f2e58(void);
void FUN_081f34b0(void *a);

void bt_hciReqFail(unsigned char op, struct bt_hciReq *r) __asm__("FUN_081ec904");

void bt_hciReqFail(unsigned char op, struct bt_hciReq *r)
{
    bt_glob.f31 = 3;
    switch (op) {
    case 1:
        bt_hciScanOff();
        return;
    case 16:
        bt_hciInqDone();
        return;
    case 17:
        r->flags &= ~1;
        bt_hciReqDoneAll(r);
        return;
    case 26:
        if (dl_contains(&bt_glob.hq[3], &r->dl))
            dl_unlink(&r->dl);
        r->done = 1;
        bt_glob.req = r;
        bt_glob.f30 = r->type;
        r->cb(&bt_glob.f30);
        return;
    case 5:
        FUN_081eec28(r, 7);
        return;
    case 6:
    case 7:
        FUN_081eec28(r, 4);
        return;
    case 15:
        FUN_081ed708(4);
        return;
    case 13:
        r->busy = 0;
        FUN_081f32d8(r->arg, 0);
        return;
    case 14:
        r->busy = 0;
        FUN_081f2e58();
        return;
    case 9:
        r->busy = 0;
        FUN_081f34b0(r->arg);
        return;
    case 10:
    case 11:
    case 12:
        r->busy = 0;
        return;
    case 25:
        d_083d8e1c = 0;
        return;
    case 18:
        bt_glob.name = 0;
        bt_glob.nameLen = 0;
        d_083d8e28 = 0;
        return;
    case 32:
        r->busy = 0;
        bt_glob.f30 = 25;
        r->cb(&bt_glob.f30);
        return;
    }
}
