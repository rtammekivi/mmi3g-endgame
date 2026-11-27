/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpool.h"

int sdp_parse(struct btp_svc *s) __asm__("FUN_081f7f48");
unsigned short bt_getBE16(unsigned char *p) __asm__("FUN_081ea024");

int btp_svcFound(struct btp_dev *d, struct btp_svc *s) __asm__("FUN_08214850");

int btp_svcFound(struct btp_dev *d, struct btp_svc *s)
{
    int ret = 1;

    if ((d->found & 2) == 0) {
        s->state = 4;
        s->attr = 25;
        ret = sdp_parse(s);
        if (ret == 0) {
            if (s->type == 2 && (s->len == 1 || s->len == 2)) {
                if (s->len == 1)
                    d->f1ec += *s->val;
                else
                    d->f1ec = bt_getBE16(s->val);
            }
            s->f2e = 1;
            d->found |= 2;
        }
        if (ret == 24) {
            if (s->len == 1)
                d->f1ec = *s->val << 8;
            goto done;
        }
    }
    if ((d->found & 3) == 0) {
        s->state = 9;
        s->attr = 0x110d;
        ret = sdp_parse(s);
        if (ret == 0) {
            if (s->type == 2 && (s->len == 1 || s->len == 2)) {
                if (s->len == 1)
                    d->f1ee += *s->val;
                else
                    d->f1ee = bt_getBE16(s->val);
            }
            s->f2e = 1;
            d->found |= 3;
        }
        if (ret == 24) {
            if (s->len == 1)
                d->f1ee = *s->val << 8;
            goto done;
        }
    }
    if ((d->found & 8) == 0) {
        s->state = 0x311;
        s->attr = 0;
        ret = sdp_parse(s);
        if (ret == 0 && s->type == 2 && (s->len == 1 || s->len == 2)) {
            if (s->len == 1)
                d->f1f0 += *s->val;
            else
                d->f1f0 = bt_getBE16(s->val);
            d->found |= 8;
        }
        if (ret == 24) {
            if (s->len == 1)
                d->f1f0 = *s->val << 8;
            goto done;
        }
    }
done:
    if (ret == 24) {
        s->f2e = 2;
        return ret;
    }
    s->state = 4;
    s->f2e = 0;
    return (d->found & 3) == 0;
}
