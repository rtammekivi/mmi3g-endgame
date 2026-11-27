/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_hciNotifyRegs(unsigned short mask) __asm__("FUN_081ec180");

void bt_hciInqResult(unsigned char ev, unsigned char *p, int rssi) __asm__("FUN_081ec238");

void bt_hciInqResult(unsigned char ev, unsigned char *p, int rssi)
{
    unsigned short off;
    unsigned char *q;
    unsigned char *s;

    for (off = 0; off < p[0] * 14u; off += 14) {
        q = p + off;
        bt_memcpy(bt_glob.inq.addr, q + 1, 6);
        bt_glob.inq.psr = q[7];
        bt_glob.inq.psm = q[8];
        bt_glob.inq.f7 = 0;
        s = q + 9;
        if (!rssi)
            s++;
        bt_glob.inq.cod = s[0] | s[1] << 8 | s[2] << 16;
        s += 3;
        bt_glob.inq.clkoff = le16_get(s);
        s += 2;
        bt_glob.inq.rssi = rssi ? *s : 127;
        bt_glob.f31 = 0;
        bt_glob.f30 = 1;
        bt_hciNotifyRegs(1);
    }
}
