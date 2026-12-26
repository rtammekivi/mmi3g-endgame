/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

struct smlc_el {
    char pad00[0x14];
    unsigned char kind;
    unsigned char flags;
};

extern struct smlc_cfg smlc_targets __asm__("d_083d4b80");

int wbxml_Decode(void *t, void *buf) __asm__("FUN_080c7360");
int smlc_SendItems(void) __asm__("FUN_080c4c98");
struct smlc_el *smlc_BuildHdr(unsigned char flags) __asm__("FUN_080c5720");
struct smlc_el *smlc_BuildAlert(unsigned char type) __asm__("FUN_080c5870");
struct smlc_el *smlc_BuildStatus(struct smlc_cmdRef *ref, unsigned char type) __asm__("FUN_080c5a44");
int smlc_Receive(void) __asm__("FUN_080c6390");
unsigned int DB_RecordOp(void *rec) __asm__("FUN_080d73f8");
struct smlc_el *sml_Begin17(unsigned char x) __asm__("FUN_080d88a8");
struct smlc_el *sml_Begin15(unsigned char x) __asm__("FUN_080d88e0");
struct smlc_el *smlc_BuildSyncHdr(void) __asm__("FUN_080d893c");
struct smlc_el *smlc_BuildChal(unsigned short code) __asm__("FUN_080d8b74");
void smlc_ItemFree(void *item) __asm__("FUN_080d91e8");
int smlc_ItemSend(void *item, int flush) __asm__("FUN_080d94b4");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");


static unsigned short smlc_NextRef(struct smlc_cmdList *l)
{
    struct smlc_cmdRef *ref = l->refs;
    unsigned short n = l->n;
    unsigned short i = 0;

    if (ref == 0 || n == 0)
        return 0;
    while (i < n) {
        if (ref->sent == 0) {
            ref->sent = 1;
            break;
        }
        i++;
        ref = &l->refs[i];
    }
    return i;
}

static int smlc_NoSync(void)
{
    return !(smlc.flags & 1);
}

static int smlc_SendTargets(void)
{
    struct smlc_cmdList *list;
    struct smlc_el *el;
    struct smlc_el *pend;
    unsigned char type;
    int ret;

    if (smlc_NoSync())
        return 0;
    for (;;) {
        if (smlc.flags & 32 || smlc.mode & 8)
            goto finish;
        pend = 0;
        el = 0;
        if (smlc.pendItem != 0) {
            if (((struct smlc_el *)smlc.pendItem)->flags & 16) {
                if (smlc.state == 7)
                    list = &smlc.cfg->add;
                else
                    list = &smlc.cfg->replace;
                if (list->refs[smlc.refIdx].status != 213) {
                    smlc_ItemFree(smlc.pendItem);
                    smlc.pendItem = 0;
                } else
                    list->refs[smlc.refIdx].status = list->status;
            }
            el = pend = smlc.pendItem;
            smlc.pendItem = 0;
        } else switch (smlc.state) {
        case 1:
        case 3:
            smlc.cfg = smlc_targets.next;
            smlc.state++;
        case 2:
        case 4:
            if (smlc.cfg == &smlc_targets)
                goto finish;
            el = smlc_BuildAlert(smlc.cfg->type);
            if (el == 0)
                return 12;
            smlc.cfg = smlc.cfg->next;
            break;
        case 5:
            if (smlc_targets.next == &smlc_targets) {
                smlc.state = 13;
                break;
            }
            smlc.cfg = smlc_targets.next;
            smlc.state++;
        case 6:
            if (smlc.cfg->lastCmdId != 200) {
                smlc.state = 12;
                break;
            }
            if (smlc.hdr <= 9)
                return 30;
            el = smlc_BuildHdr(1);
            if (el == 0)
                return 12;
            smlc.cfg->noMeta = smlc.cmdId;
            smlc.state++;
            break;
        case 7:
            type = 22;
            list = &smlc.cfg->add;
            goto send;
        case 8:
            type = 24;
            list = &smlc.cfg->replace;
            goto send;
        case 10:
            type = 23;
            list = &smlc.cfg->copy;
send:
            smlc.flags |= 4;
            smlc.refIdx = smlc_NextRef(list);
            if (list->n > smlc.refIdx) {
                el = smlc_BuildStatus(&list->refs[smlc.refIdx], type);
                if (el == 0) {
                    if (smlc.itemStatus == 101)
                        return 2;
                    if (smlc.itemStatus == 12)
                        return 12;
                } else {
                    smlc.cfg->itemCmdId = list->status = list->refs[smlc.refIdx].status;
                }
            } else {
                smlc.refIdx = 0;
                smlc.state++;
            }
            smlc.itemStatus = 0;
            break;
        case 11:
            el = smlc_BuildHdr(2);
            if (el == 0)
                return 12;
        case 9:
            smlc.state++;
            break;
        case 12:
            smlc.flags &= ~4;
            smlc.cfg = smlc.cfg->next;
            if (smlc.cfg != &smlc_targets) {
                smlc.state = 6;
                break;
            }
            if (!(smlc.flags & 16))
                smlc.state = 13;
        case 13:
finish:
            if (!(smlc.flags & 1))
                return 0;
            smlc.flags |= 2;
            if (smlc.authNonce != 0) {
                el = smlc_BuildChal(223);
                if (el == 0)
                    return 12;
                internStarRec_PAL_free((void *)smlc.authNonce);
                smlc.authNonce = 0;
                smlc.cmdDone = 0;
                smlc.cmd = 5;
                if (DB_RecordOp(&smlc.cmd) < 200)
                    smlc.flags |= 0x4000008;
                break;
            }
            if (smlc.flags & 0x4000000)
                return 2;
        case 14:
            return 0;
        }
        if (el != 0) {
            ret = smlc_ItemSend(el, 0);
            if (ret != 0) {
                if (ret != 2) {
                    if (ret == 31) {
                        if (el->kind == 21) {
                            smlc.cmdId--;
                            smlc.state--;
                            smlc_ItemFree(el);
                            return 31;
                        }
                        if (el == pend && !(el->flags & 16)) {
                            if (smlc.state == 7)
                                smlc.cfg->add.refs[smlc.refIdx].status = 413;
                            else if (smlc.state == 8)
                                smlc.cfg->replace.refs[smlc.refIdx].status = 413;
                            smlc_ItemFree(el);
                            continue;
                        }
                    }
                    smlc.pendItem = el;
                }
                return ret;
            }
        }
    }
}

int smlc_OnItem(void) __asm__("FUN_080c5048");

int smlc_OnItem(void)
{
    unsigned int ret = 0;
    struct smlc_el *el;

    if (smlc.flags & 32)
        goto out;
    if (wbxml_Decode(smlc.wbx, 0) == 0) {
        smlc.flags |= 128;
        ret = 2;
        goto out;
    }
    for (;;) {
        if (smlc.flags & 32) {
            ret = 0;
            goto out;
        }
        el = 0;
        switch (smlc.hdr) {
        case 10:
            if (!(smlc.flags & 0x1000)) {
                smlc.msgEv.id = smlc.resp++;
                smlc.msgEv.max = smlc.openMode;
                smlc_Notify(16, 200);
            }
            el = sml_Begin17(1);
            if (el == 0) {
                ret = 2;
                goto out;
            }
            smlc.used = 0;
            break;
        case 11:
            el = smlc_BuildSyncHdr();
            if (el == 0) {
                ret = 12;
                goto out;
            }
            break;
        case 12:
            el = sml_Begin15(1);
            if (el == 0) {
                ret = 2;
                goto out;
            }
            break;
        case 0:
            smlc.flags &= ~16;
        case 13:
            ret = smlc_Receive();
            break;
        case 1:
        case 14:
            ret = smlc_SendItems();
            break;
        case 2:
            if (smlc.flags & 4) {
                smlc.hdr = 10;
                continue;
            }
        case 15:
            if (smlc.flags & 4) {
                el = smlc_BuildHdr(1);
                if (el == 0) {
                    ret = 12;
                    goto out;
                }
                break;
            }
            smlc.hdr++;
        case 3:
        case 16:
            ret = smlc_SendTargets();
            break;
        case 17:
            if (smlc.flags & 4) {
                el = smlc_BuildHdr(2);
                if (el == 0) {
                    ret = 2;
                    goto out;
                }
                break;
            }
            smlc.hdr++;
        case 18:
            el = sml_Begin15(2);
            if (el == 0) {
                ret = 2;
                goto out;
            }
            break;
        case 19:
            el = sml_Begin17(2);
            if (el == 0) {
                ret = 2;
                goto out;
            }
            break;
        case 4:
            if ((!(smlc.flags & 1) && !(smlc.mode & 8)) || smlc.flags & 0x1000) {
                if (smlc.status == 0) {
                    smlc.item = smlc_BuildChal(222);
                    if (smlc.item == 0) {
                        ret = 2;
                        goto out;
                    }
                }
                ret = 30;
                break;
            }
            if (smlc.status != 0) {
                if (smlc.cb->mode == 2) {
                    ret = 30;
                    break;
                }
                smlc_ItemFree(smlc.status);
                smlc.status = 0;
            }
        case 20:
            if (smlc.flags & 2) {
                unsigned int flags = smlc.flags;

                smlc.flags &= ~0x1003;
                if (!(flags & 32) && !(smlc.mode & 8))
                    smlc.state++;
            }
            smlc.hdr = 0;
            ret = 0;
            goto out;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            break;
        }
        if (el != 0) {
            smlc.hdr++;
            ret = smlc_ItemSend(el, 1);
            if (ret != 0) {
                ret = 2;
                goto out;
            }
        } else {
            switch (ret) {
            case 30:
                smlc.hdr = 10;
                break;
            case 0:
            case 31:
                smlc.hdr++;
                break;
            case 1:
                smlc.hdr = 20;
                break;
            case 2:
            case 12:
                goto out;
            }
        }
    }
out:
    return ret;
}
