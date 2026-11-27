/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

struct hci_pkt {
    int pad[2];
    unsigned short len;
    void *data;
    unsigned char type;
};

extern int hci_monitorOn __asm__("d_083b6eb8");
extern int hci_monitorMode __asm__("d_083b6ebc");

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
int hci_monitorWrite(int len, void *data, int owned) __asm__("FUN_081e24c0");

int hci_monitorPacket(struct hci_pkt *p) __asm__("FUN_081e26bc");

int hci_monitorPacket(struct hci_pkt *p)
{
    int ret = 0;
    unsigned char *buf;

    if (hci_monitorMode != 0 && hci_monitorOn != 0) {
        if (p == 0)
            return 1;
        buf = internStarRec_PAL_malloc(p->len + 4);
        if (buf == 0)
            ret = 1;
        else {
            *(unsigned short *)buf = p->len;
            buf[2] = 1;
            switch (p->type) {
            case 1:
                buf[3] = 1;
                break;
            case 2:
                buf[3] = 4;
                break;
            case 4:
                buf[3] = 2;
                break;
            case 8:
                buf[3] = 3;
                break;
            default:
                return 1;
            }
            StarRec_PAL_memcpy(buf + 4, p->data, p->len);
            if (hci_monitorWrite(p->len + 4, buf, 1) != 0)
                ret = 1;
        }
    }
    return ret;
}
