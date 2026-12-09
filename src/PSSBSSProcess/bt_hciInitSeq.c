/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

struct bt_hciTmr {
    char pad0[0x20];
    void (*cb)(unsigned char ev, int len, unsigned char *p);
};

struct bt_hciLocalReq {
    struct dl dl;
    signed char type;
    char pad9[3];
    long long fc;
};

extern struct bt_hciTmr bt_hciTmrA __asm__("d_083d6ea8");
extern unsigned char bt_hciTmrEv __asm__("d_083d6ecc");

void bt_hciInitDone(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ed4f8");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciNotifyAll(void) __asm__("FUN_081ec30c");
void bt_hciKick(void) __asm__("FUN_081ebc34");
int db_load() __asm__("FUN_081e1ef8");

void bt_hciInitSeq(unsigned char step) __asm__("FUN_081ed110");

void bt_hciInitSeq(unsigned char step)
{
    struct bt_hciLocalReq r;
    unsigned short op;
    unsigned char len;
    unsigned char n;

    r.fc = 0;
    __asm__ volatile ("");
    switch (step) {
    case 1:
        bt_hciTmrA.cb = bt_hciInitDone;
        bt_hciTmrEv = 14;
        bt_glob.f17b = 0;
        bt_glob.key[2].valid = 0xff;
        bt_glob.key[1].valid = 0xff;
        le16_put(&bt_glob.f63, 0x2000);
        op = 0xc18;
        len = 2;
        goto send;
    case 3:
        switch (++bt_glob.f17b) {
        case 1:
            bt_hciSend(0xc17, 0);
            return;
        case 2:
            bt_hciSend(0x1001, 0);
            return;
        case 3:
            op = 0x1003;
            len = 0;
            goto send;
        case 4:
            op = 0x1009;
            len = 0;
            goto send;
        case 5:
            if (bt_glob.cmd[0].op == 0) {
                bt_glob.codCur = bt_glob.codService | bt_glob.codDevice;
                le32_put(&bt_glob.f63, bt_glob.codCur);
                op = 0xc24;
                len = 3;
                goto send;
            }
            bt_glob.f17b++;
        case 6:
            n = bt_glob.nameLen;
            if (n && bt_glob.cmd[1].op == 0) {
                bt_memcpy(&bt_glob.f63, bt_glob.name, n > 248 ? 248 : n);
                op = 0xc13;
                len = 248;
                goto send;
            }
            bt_glob.f17b++;
        case 7:
            if ((bt_glob.f50 & 12) == 0) {
                bt_glob.f63 = 0;
                op = 0xc1a;
                len = 1;
                send:
                bt_hciSend(op, len);
                return;
            }
            bt_glob.f17b++;
        case 8:
            bt_glob.hciState = 1;
            db_load(bt_glob.f20f4);
            r.dl.next = r.dl.prev = 0;
            *(signed char *)((char *)&r + 8) = -2;
            bt_glob.cur = &r;
            bt_glob.f31 = 0;
            bt_glob.f30 = 101;
            bt_hciNotifyAll();
            bt_glob.cur = 0;
            bt_hciKick();
            return;
        default:
            return;
        }
        break;
    default:
        return;
    }
}
