/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

struct smlc_buf {
    char pad00[4];
    void *base;
    char pad08[0x0c - 0x08];
    void *ownBase;
    void *data;
    char pad14[0x18 - 0x14];
    void *ownData;
};

struct smlc_pend {
    char pad00[0x3c];
    void *data;
};

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void smlc_ItemFree(void *item) __asm__("FUN_080d91e8");
void wbxml_FreePkt(void *t, void *m) __asm__("FUN_080c716c");
void wbxml_Close(void *t) __asm__("FUN_080c7218");
int smlc_SyncTargets(unsigned short status) __asm__("FUN_080c4eb8");

static int dl_isEmpty(struct dl *h)
{
    return h->next == h;
}

int smlc_Finish(void) __asm__("FUN_080c4800");

int smlc_Finish(void)
{
    int ret = 2;
    unsigned short status;
    struct dl *n;
    struct smlc_buf *b;

    if (smlc.state == 0)
        ret = 1;
    else {
        if (smlc.flags & 0x808) {
            ret = 11;
            goto done;
        }
        smlc.flags |= 0x800;
        if (smlc.state <= 14 && (smlc.flags & 0x180) == 0x100) {
            ret = ((int (*)(void))smlc.onItem)();
            if (ret != 0) {
                if ((smlc.flags & 0x188) == 0x100)
                    smlc_Notify(14, 200);
                goto out;
            }
            ret = 2;
        }
    if (smlc.state == 14 && !(smlc.flags & 64)
        && (smlc.cb->mode != 1 || (smlc.flags & 0x140) == 0x100 || (smlc.flags & 0x60) == 0x20)) {
        if (smlc.flags & 32 && smlc.mode & 8)
            status = 401;
        else
            status = smlc.timeout;
        while (!dl_isEmpty(&smlc.items)) {
            n = dl_removeHead(&smlc.items);
            if (((struct smlc_pend *)n)->data != 0)
                internStarRec_PAL_free(((struct smlc_pend *)n)->data);
            smlc.ev.str = (char *)n;
            smlc.ev.cred = 0;
            smlc_Notify(6, 101);
        }
        if (smlc.status != 0)
            smlc_ItemFree(smlc.status);
        if (smlc.pendItem != 0)
            smlc_ItemFree(smlc.pendItem);
        if (smlc.item != 0)
            smlc_ItemFree(smlc.item);
        if (smlc.dev != 0)
            wbxml_FreePkt(smlc.wbx, smlc.dev);
        if (smlc.authNonce != 0)
            internStarRec_PAL_free((void *)smlc.authNonce);
        wbxml_Close(smlc.wbx);
        if (smlc.cb->mode <= 3) {
            ret = smlc_SyncTargets(status);
            if (ret != 0) {
                smlc.flags |= 8;
                goto out;
            }
        }
        b = (struct smlc_buf *)smlc.cred;
        smlc.ev.cred = b;
        if (b != 0) {
            if (b->ownData != b->ownBase)
                internStarRec_PAL_free(b->ownData);
            ((struct smlc_buf *)smlc.cred)->ownData = 0;
        }
        b = (struct smlc_buf *)smlc.rx;
        smlc.ev.rx = b;
        if (b != 0) {
            if (b->data != 0 && b->data != b->base)
                internStarRec_PAL_free(b->data);
            ((struct smlc_buf *)smlc.rx)->data = 0;
        }
        smlc.ev.u.data = smlc.nonce;
        smlc.ev.len = smlc.noncelen;
        smlc.ev.str = (char *)smlc.cb;
        smlc.cb->seq = smlc.seq;
        smlc.state = 15;
        smlc_Notify(8, status);
    }
    if (smlc.state == 15)
        ret = 0;
    }
out:
    smlc.flags &= ~0x800;
done:
    return ret;
}
