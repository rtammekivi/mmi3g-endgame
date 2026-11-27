/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"
#include "wbxml.h"

extern struct dl smlc_targets __asm__("d_083d4b80");

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
char *wbxml_StrDup(struct wbxml_in *s, const char *src) __asm__("FUN_080da20c");
void smlc_OnItem(void) __asm__("FUN_080c5048");
void smlc_OnEvent(struct wbxml_ev *ev) __asm__("FUN_080d979c");

int smlc_Open(struct smlc_cb *cb, int mode) __asm__("FUN_080c3fd0");

int smlc_Open(struct smlc_cb *cb, int mode)
{
    int ret;

    if (cb == 0 || cb->notify == 0)
        return 18;
    if ((unsigned int)(cb->mode - 1) > 1)
        return 18;
    if (mode != 1 && cb->uri == 0)
        return 18;
    if ((unsigned short)(cb->maxMsg - 1) < 0x1ff)
        return 18;
    bt_memset(&smlc, 0, sizeof(smlc));
    smlc.msgId = 1;
    smlc.cmdId = 1000;
    smlc.resp = 1;
    smlc.timeout = 200;
    smlc.state = 3;
    { struct dl *l = &smlc.items; l->prev = l; smlc.items.next = l; }
    smlc.msg.data = smlc.buf;
    smlc.msg.size = 0x400;
    if (mode == 1) {
        smlc.flags = 0x40000;
        smlc.hdr = 0;
        smlc.openMode = mode;
    } else {
        ret = 12;
        if (wbxml_StrDup((struct wbxml_in *)&smlc.tgtUri, cb->uri) == 0)
            goto out;
        smlc.flags = 0x501;
        smlc.hdr = 10;
        smlc.seq = ++cb->seq;
        if (cb->mode == 2) {
            smlc.state = 1;
            smlc.resp = 0;
        }
    }
    smlc_targets.next = &smlc_targets;
    smlc_targets.prev = &smlc_targets;
    if (cb->mode <= 3)
        smlc.onItem = smlc_OnItem;
    ret = 0;
    wbxml_Init((struct wbxml *)smlc.wbx, 0, smlc_OnEvent);
    wbxml_QueueOut((struct wbxml *)smlc.wbx, (struct wbxml_item *)&smlc.msg);
    smlc.cb = cb;
out:
    if (ret != 0) {
        if (smlc.tgtUri != 0)
            internStarRec_PAL_free(smlc.tgtUri);
        smlc.state = 0;
    }
    return ret;
}
