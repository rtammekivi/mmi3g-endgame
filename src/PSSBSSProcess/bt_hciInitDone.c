/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

extern unsigned short bt_hciAclMax __asm__("d_083d8e5e");
extern unsigned char bt_hciVersion __asm__("d_083d8e6d");
extern unsigned char bt_hciFeatures[8] __asm__("d_083d8e6e");
extern unsigned char bt_hciAddr[6] __asm__("d_083d8e60");
extern unsigned char bt_hciScanSet __asm__("d_083d8d96");

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_hciInitSeq(unsigned char step) __asm__("FUN_081ed110");

void bt_hciInitDone(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ed4f8");

void bt_hciInitDone(unsigned char ev, int len, unsigned char *p)
{
    unsigned char st = 0;
    unsigned char a, v;
    struct dl *q;

    switch (ev) {
    case 14:
        st = p[3];
        break;
    case 15:
        st = p[0];
        break;
    }
    if (st == 0) {
        switch (bt_glob.f17b) {
        case 0:
            st = 0;
            break;
        case 1:
            bt_hciAclMax = le16_get(p + 4);
            break;
        case 2:
            a = p[4];
            if (a == 3 || p[7] == 3) {
                v = 3;
                goto set;
            }
            if (a == 2 || p[7] == 2) {
                v = 2;
set:
                bt_hciVersion = v;
                break;
            }
            if (a != 0 && p[7] != 0)
                v = 1;
            else
                v = 0;
            goto set;
        case 3:
            bt_memcpy(bt_hciFeatures, p + 4, 8);
            break;
        case 4:
            bt_memcpy(bt_hciAddr, p + 4, 6);
            break;
        case 7:
            bt_hciScanSet = 0;
            break;
        }
    }
    q = &bt_glob.f58;
    if (q->next)
        bt_glob.f50 |= 32;
    else
        bt_hciInitSeq(3);
}
