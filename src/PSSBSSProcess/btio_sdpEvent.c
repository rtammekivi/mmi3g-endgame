/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

int sdp_parse(struct btio_sdp *s) __asm__("FUN_081f7f48");
int bt_chAccept(int link, unsigned char srv, void *ch, unsigned char n) __asm__("FUN_081f3ca8");
unsigned char btp_svcSearch(struct btio_sdp *s, unsigned char a) __asm__("FUN_081f86f8");
void btio_sdpEvent(unsigned char *ev) __asm__("FUN_08226a9c");

static inline int btio_accept(struct btio_dev *d, unsigned char *chn)
{
    if (bt_chAccept(d->lnk.link, *chn, &d->ch, d->f9e) == 2)
        return 0;
    return 1;
}

void btio_sdpEvent(unsigned char *ev)
{
    struct btio_sdp *p = *(struct btio_sdp **)(ev + 8);
    unsigned char *chn = (unsigned char *)p - 4;
    struct btio_dev *d = (struct btio_dev *)(chn - 0x148);
    unsigned char up = d->up;
    int r;

    switch (ev[0]) {
    case 0x32:
        r = sdp_parse(p);
        if (r == 0) {
            if (up) {
                int link = p->link;
                unsigned char ch = *p->val;

                if (link != 0) {
                    d->lnk.link = link;
                    *chn = ch;
                }
                r = d->excl;
                if (r != 2)
                    r = btio_accept(d, chn);
                else
                    r = 0;
                if (r != 0)
                    break;
                return;
            }
            break;
        }
        if (r == 0x18) {
            p->f2e = 2;
            btp_svcSearch(p, 1);
        }
        return;
    case 0x33:
    case 0x34:
        break;
    default:
        return;
    }
    btio_lnkRelease(&d->lnk, d->lnk.link, 19, 0);
    d->excl = 0;
    d->up = 0;
    d->f7 = 0;
    btio_error((struct btio_dev *)d->f0, 2);
}
