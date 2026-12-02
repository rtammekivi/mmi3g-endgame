/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

struct hci_frag {
    void *data;
    unsigned short len;
};

struct hci_cmd {
    int pad[2];
    unsigned char hdr[4];
    unsigned char count;
    struct hci_frag frag[3];
    unsigned char type;
};

extern int hci_monitorOn __asm__("d_083b6eb8");
extern int hci_monitorMode __asm__("d_083b6ebc");

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
int hci_monitorWrite(int len, void *data, int owned) __asm__("FUN_081e24c0");

int hci_monitorCmd(struct hci_cmd *c) __asm__("FUN_081e256c");

int hci_monitorCmd(struct hci_cmd *c)
{
    int ret = 0;
    unsigned total;
    unsigned hdr = 0;
    unsigned char type;
    unsigned char *buf;
    unsigned char *p;
    int i;

    if (hci_monitorMode != 0 && hci_monitorOn != 0) {
        if (c == 0)
            return 1;
        switch (c->type) {
        case 1:
            hdr = 3;
            type = 1;
            break;
        case 2:
            type = 4;
            break;
        case 4:
            hdr = 4;
            type = 2;
            break;
        case 8:
            type = 3;
            hdr = type;
            break;
        default:
            return 1;
        }
        total = hdr;
        for (i = 0; i < c->count; i++)
            total += c->frag[i].len;
        buf = internStarRec_PAL_malloc(total + 4);
        if (buf == 0)
            ret = 1;
        else {
            p = buf;
            *(unsigned short *)buf = total;
            buf[2] = 0;
            buf[3] = type;
            StarRec_PAL_memcpy(buf + 4, c->hdr, hdr);
            for (i = 0; i < c->count; i++) {
                StarRec_PAL_memcpy(p + hdr + 4, c->frag[i].data, c->frag[i].len);
                p += c->frag[i].len;
            }
            if (hci_monitorWrite(total + 4, buf, 1) != 0)
                ret = 1;
        }
    }
    return ret;
}
