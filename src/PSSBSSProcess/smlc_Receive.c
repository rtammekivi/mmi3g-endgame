/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"
#include "wbxml.h"

struct smlc_loc {
    char pad00[8];
    struct wbxml_in uri;
};

struct smlc_pcdata {
    unsigned char type;
    struct smlc_pcdata *next;
    char *data;
    unsigned short len;
    char pad10[24 - 16];
};

struct smlc_itemMeta {
    char pad00[0x34];
    struct wbxml_in size;
    struct wbxml_in mtype;
};

struct smlc_rxItem {
    struct smlc_rxItem *next;
    struct smlc_pcdata pc;
    struct smlc_itemMeta *meta;
    struct smlc_loc *src;
    struct smlc_loc *tgt;
    unsigned char flags;
    unsigned short status;
    char luid[8];
};

struct smlc_rxCmd {
    char pad00[0x14];
    unsigned char kind;
    unsigned char flags;
    char pad16[0x18 - 0x16];
    unsigned char opts;
    char pad19[0x28 - 0x19];
    struct smlc_rxItem *items;
    struct smlc_itemMeta *meta;
    char pad30[0x44 - 0x30];
    struct wbxml_in tgt;
};

struct smlc_rxStatus {
    char pad00[0x30];
    struct wbxml_in cmdRef;
    char pad38[0x3c - 0x38];
    struct wbxml_in data;
    char pad44[0x48 - 0x44];
    struct wbxml_in msgRef;
};

struct smlc_txItem {
    struct dl link;
    char pad08[0x34 - 0x08];
    char cmdId[8];
    void *buf;
};

struct smlc_mapPkt {
    char pad00[0x28];
    void *items;
};

struct smlc_userEv {
    void *luid;
    void *ref;
    struct smlc_cfg *cfg;
    unsigned char cmd;
};

struct smlc_target {
    char pad00[0x3e];
    char anchor[0x88 - 0x3e];
    void *user;
};

#define rxItem ((struct smlc_rxItem *)smlc.sess)
#define rxCmd ((struct smlc_rxCmd *)smlc.dev)
#define rxTarget ((struct smlc_cfg *)smlc.auth)

extern struct smlc_cfg smlc_targets __asm__("d_083d4b80");
extern const char s_textPlain[] __asm__("d_082e3af0");

int smlc_SendItemStatus(void *cmd) __asm__("FUN_080d9660");
int smlc_SendStatus(void *cmd, unsigned short status) __asm__("FUN_080d9734");
int smlc_SyncHdr(void *h) __asm__("FUN_080d9970");
int smlc_HdrStatus(void *s) __asm__("FUN_080d9c1c");
int smlc_LoadItems(void *d) __asm__("FUN_080d9ce8");
int smlc_AuthStatus(void *d, unsigned short code) __asm__("FUN_080d9ef4");
int wbxml_StrToUInt(struct wbxml_in *s) __asm__("FUN_080da1ac");
unsigned char wbxml_StrCmp(struct wbxml_in *s, const char *b) __asm__("FUN_080da1f4");
struct smlc_cfg *smlc_FindTarget(struct wbxml_in *uri) __asm__("FUN_080c6094");
void *smlc_NewMapItem(void *it) __asm__("FUN_080c5bf4");
void *smlc_AddMapItem(void *s) __asm__("FUN_080c5cd0");
void *smlc_BuildChal(unsigned short code) __asm__("FUN_080d8b74");
int smlc_ItemSend(void *item, int flush) __asm__("FUN_080d94b4");
void smlc_ItemFree(void *item) __asm__("FUN_080d91e8");
unsigned int DB_RecordOp(void *rec) __asm__("FUN_080d73f8");
int DataAccess_SmlUserCallback1(void *id, void *list, int op) __asm__("FUN_080d75e8");
void DataAccess_SmlUserCallback4(void *p) __asm__("FUN_080d76b4");
unsigned short bt_os_strlen(const char *s) __asm__("FUN_081d5cac");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void *memcpy(void *d, const void *s, unsigned int n);
void *smlc_malloc(unsigned short n) __asm__("internStarRec_PAL_malloc");

static __inline__ void smlc_StrCopy(char *d, const char *s)
{
    unsigned short n = bt_os_strlen(s) + 1;

    bt_memcpy(d, s, n);
}

static int smlc_OnSync(struct smlc_rxCmd *d)
{
    int ret = 0;

    if (d->flags & 1) {
        if (smlc.trace == 0) {
            smlc.trace++;
            smlc.auth = 0;
            if (d->tgt.len != 0)
                smlc.auth = (struct smlc_auth *)smlc_FindTarget(&d->tgt);
        }
        if (smlc.trace == 1) {
            if (rxTarget != 0) {
                smlc.pending = 200;
                if (smlc.cb->mode == 1) {
                    smlc.mapItem = smlc_NewMapItem(d);
                    if (smlc.mapItem == 0)
                        return 2;
                }
            } else
                smlc.pending = 404;
        }
    }
    if (d->flags & 2) {
        if (smlc.mapItem != 0) {
            if (((struct smlc_mapPkt *)smlc.mapItem)->items != 0) {
                ret = smlc_ItemSend(smlc.mapItem, 0);
                if (ret != 0 && ret != 2)
                    return ret;
            } else
                smlc_ItemFree(smlc.mapItem);
            smlc.mapItem = 0;
        }
    }
    return ret;
}

static int smlc_StartTarget(struct smlc_cfg *cfg, unsigned short code)
{
    int ret = 0;

    switch (cfg->type) {
    case 0:
    case 2:
        if (code == 200) {
            while (smlc.hasItem <= 4) {
                switch (smlc.hasItem) {
                case 0:
                    ret = DataAccess_SmlUserCallback1(cfg, &cfg->add, 1);
                    break;
                case 1:
                    ret = DataAccess_SmlUserCallback1(cfg, &cfg->copy, 2);
                    break;
                case 2:
                    ret = DataAccess_SmlUserCallback1(cfg, &cfg->replace, 4);
                    break;
                case 3:
                case 4:
                    ret = 0;
                    break;
                }
                if (ret != 12)
                    smlc.hasItem++;
                if (ret != 0)
                    return ret;
            }
            break;
        }
    case 1:
    case 3:
        while (smlc.hasItem <= 4) {
            switch (smlc.hasItem) {
            case 0:
                ret = DataAccess_SmlUserCallback1(cfg, &cfg->replace, 255);
                break;
            case 2:
                ret = DataAccess_SmlUserCallback1(cfg, &cfg->copy, 2);
                break;
            case 3:
                if (cfg->copy.n != 0) {
                    cfg->copy.refs->status = cfg->copy.n;
                    cfg->copy.n = 0;
                }
                break;
            case 1:
            case 4:
                ret = 0;
                break;
            }
            if (ret != 12)
                smlc.hasItem++;
            if (ret != 0)
                return ret;
        }
        break;
    }
    smlc.hasItem = 0;
    return 0;
}

static int smlc_OnStatus(struct smlc_rxStatus *d)
{
    unsigned short code;
    unsigned short ref;
    struct smlc_cfg *cfg;
    struct smlc_cmdList *list;
    struct smlc_txItem *it;
    struct dl *l;
    unsigned short i;
    int r = 0;

    code = wbxml_StrToUInt(&d->data);
    ref = wbxml_StrToUInt(&d->cmdRef);
    wbxml_StrToUInt(&d->msgRef);
    if (ref == 0)
        return smlc_AuthStatus(d, code);
    if ((code == 401 || code == 407) && smlc.cred != 0)
        return 0;
    for (cfg = smlc_targets.next; cfg != &smlc_targets; cfg = cfg->next) {
        if (cfg->noMeta <= ref && cfg->itemCmdId >= ref) {
            if (cfg->add.status >= ref)
                list = &cfg->add;
            else if (cfg->replace.status >= ref)
                list = &cfg->replace;
            else
                list = &cfg->copy;
            for (i = 0; i < list->n; i++)
                if (list->refs[i].status == ref) {
                    list->refs[i].status = code;
                    return 0;
                }
        } else if (cfg->lastCmdId == ref) {
            if (code == 200 || code == 508) {
                if (smlc.cb->mode == 1) {
                    r = smlc_StartTarget(cfg, code);
                    if (r != 0) {
                        if (r == 2)
                            smlc.flags |= 8;
                        return r;
                    }
                }
                smlc_StrCopy(((struct smlc_target *)cfg)->anchor, cfg->srcUri);
            }
            cfg->lastCmdId = code;
            if (code == 508) {
                cfg->lastCmdId = 200;
                smlc.done.item = cfg;
                smlc_Notify(11, 200);
            }
            return 0;
        }
    }
    l = &smlc.items;
    it = (struct smlc_txItem *)l->next;
    if (it != (struct smlc_txItem *)l) {
        if (wbxml_StrCmp(&d->cmdRef, it->cmdId) == 0) {
            dl_removeHead(l);
            if (it->buf != 0)
                internStarRec_PAL_free(it->buf);
            smlc.done.item = it;
            smlc.done.uri = d;
            smlc_Notify(6, code);
            return 0;
        }
    }
    return 0;
}

static __inline__ unsigned int smlc_PcdataLen(struct smlc_pcdata *p)
{
    unsigned int n = 0;

    while (p != 0) {
        n += p->len;
        p = p->next;
    }
    return n;
}

static int smlc_OnChunk(void)
{
    struct wbxml_in *s;
    unsigned int n;
    struct smlc_pcdata *p;

    switch (smlc.trace) {
    case 50:
        if (rxItem->src != 0 && rxItem->src->uri.len != 0)
            s = &rxItem->src->uri;
        else if (rxItem->tgt != 0 && rxItem->tgt->uri.len != 0)
            s = &rxItem->tgt->uri;
        else
            s = 0;
        if (smlc.authNonce == 0) {
            if (s == 0) {
                rxItem->status = 412;
                smlc.trace = 5;
                break;
            }
            smlc.authNonce = smlc_malloc(s->len + 1);
            if (smlc.authNonce == 0)
                return 12;
            bt_memcpy((void *)smlc.authNonce, s->data, s->len + 1);
            if (s == &rxItem->src->uri)
                smlc.flags |= 0x2000;
            else
                smlc.flags &= ~0x2000;
            smlc.chunkLeft = smlc.itemSize;
        }
        if (s != 0 && wbxml_StrCmp(s, smlc.authNonce) != 0) {
            smlc.trace = 51;
            break;
        }
        n = 0;
        for (p = &rxItem->pc; p != 0; p = p->next)
            n += p->len;
        if (n > smlc.chunkLeft || (n < smlc.chunkLeft && !(rxItem->flags & 64))) {
            smlc.trace = 56;
            break;
        }
        if (!(rxItem->flags & 64)) {
            internStarRec_PAL_free((void *)smlc.authNonce);
            smlc.authNonce = 0;
        }
        smlc.chunkLeft -= n;
        smlc.trace = 2;
        break;
    case 51:
        smlc.item = smlc_BuildChal(223);
        if (smlc.item == 0)
            return 2;
        smlc.trace++;
    case 52:
    case 56:
        if (smlc.authNonce != 0) {
            internStarRec_PAL_free((void *)smlc.authNonce);
            smlc.authNonce = 0;
        }
        smlc.cmd = 5;
        smlc.cmdDone = 0;
        rxItem->status = DB_RecordOp(&smlc.cmd);
        smlc.trace++;
        break;
    case 53:
    case 57:
        if (rxItem->status < 200) {
            smlc.flags |= 0x4000008;
            return 2;
        }
        smlc.trace++;
        break;
    case 54:
        smlc.trace = 1;
        break;
    case 58:
        rxItem->status = 424;
        smlc.trace = 5;
        break;
    case 55:
        break;
    }
    return 0;
}

static int smlc_OnCmd(struct smlc_rxCmd *d)
{
    struct smlc_userEv ev;
    unsigned int n;
    int r;

    smlc.pending = 1;
    for (;;) {
        switch (smlc.trace) {
        case 0:
            smlc.sess = (struct smlc_sess *)d->items;
            smlc.trace++;
        case 1:
            if (rxTarget == 0) {
                rxItem->status = 404;
                smlc.trace = 5;
                break;
            }
            bt_memset(&smlc.cmd, 0, 36);
            smlc.stCfg = rxTarget;
            smlc.cmdDone = 0;
            smlc.stNonce = ((struct smlc_target *)rxTarget)->user;
            if (d->kind == 23)
                smlc.cmd = 3;
            else {
                if (d->kind == 24 && (rxItem->tgt != 0 || smlc.cb->mode == 2))
                    smlc.cmd = 2;
                else
                    smlc.cmd = 1;
                n = smlc_PcdataLen(&rxItem->pc);
                if (rxItem->meta != 0 && rxItem->meta->size.len != 0)
                    smlc.itemSize = wbxml_StrToUInt(&rxItem->meta->size);
                else if (d->meta != 0 && d->meta->size.len != 0)
                    smlc.itemSize = wbxml_StrToUInt(&d->meta->size);
                else
                    smlc.itemSize = n;
                if (rxItem->meta != 0 && rxItem->meta->mtype.len != 0)
                    smlc.itemType = rxItem->meta->mtype.data;
                else if (d->meta != 0 && d->meta->mtype.len != 0)
                    smlc.itemType = d->meta->mtype.data;
                else
                    smlc.itemType = s_textPlain;
            }
            if (smlc.cb->mode == 1) {
                if (rxItem->tgt != 0) {
                    if (rxItem->tgt->uri.len > 8) {
                        rxItem->status = 414;
                        smlc.trace = 5;
                        break;
                    }
                    bt_memcpy(rxItem->luid, rxItem->tgt->uri.data, rxItem->tgt->uri.len);
                }
                smlc.stRef = rxItem->luid;
            }
            if (smlc.cb->mode == 2) {
                if (rxItem->src == 0 || rxItem->src->uri.len == 0) {
                    rxItem->status = 400;
                    smlc.trace = 5;
                    break;
                }
                smlc.stRef = rxItem->src->uri.data;
                smlc.stLuid = rxItem->luid;
            }
            if ((rxItem->flags & 64) || smlc.authNonce != 0) {
                smlc.trace = 50;
                break;
            }
            smlc.trace++;
        case 2:
            if (smlc.cmd != 3) {
                smlc.chalData = rxItem->pc.data;
                smlc.chalLen = rxItem->pc.len;
                if (rxItem->pc.next != 0 || (rxItem->flags & 64))
                    smlc.cmdDone = 1;
            }
            rxItem->status = DB_RecordOp(&smlc.cmd);
            smlc.trace++;
            break;
        case 3:
            if (rxItem->status < 200) {
                smlc.flags |= 0x4000008;
                return 2;
            }
            smlc.trace++;
        case 4:
            if (rxItem->status == 213 && rxItem->pc.next != 0) {
                memcpy(&rxItem->pc, rxItem->pc.next, sizeof(struct smlc_pcdata));
                smlc.cmdDone = 0;
                smlc.trace = 2;
                break;
            }
            if (smlc.cb->mode == 1) {
                if ((rxItem->tgt == 0 || wbxml_StrCmp(&rxItem->tgt->uri, rxItem->luid) != 0)
                    && rxItem->luid[0] != 0 && rxItem->status < 299) {
                    if (smlc_AddMapItem(rxItem) == 0)
                        return 2;
                }
            } else if (rxItem->luid[0] != 0 && rxItem->status < 299) {
                ev.luid = smlc.stLuid;
                ev.ref = smlc.stRef;
                ev.cfg = rxTarget;
                ev.cmd = smlc.cmd;
                DataAccess_SmlUserCallback4(&ev);
            }
            smlc.trace++;
        case 5:
            smlc.sess = (struct smlc_sess *)rxItem->next;
            if (rxItem == 0)
                return 0;
            smlc.trace = 1;
            break;
        default:
            r = smlc_OnChunk();
            if (r != 0)
                return r;
            break;
        }
    }
}

int smlc_Receive(void) __asm__("FUN_080c6390");

int smlc_Receive(void)
{
    int empty;
    int ret;

    if (smlc.status != 0 && smlc.hdr > 10) {
        ret = smlc_ItemSend(smlc.status, 0);
        smlc.status = 0;
        if (ret != 0)
            return ret;
    }
    while (!(smlc.flags & 0x420)) {
        ret = 0;
        if (rxCmd == 0) {
            smlc.dev = wbxml_Run((struct wbxml *)smlc.wbx, &empty);
            if (rxCmd == 0) {
                if (empty == 1)
                    smlc_StartTimer(412);
                if (smlc.timeout == 200)
                    return 12;
                return 2;
            }
            smlc.pending = 0;
            smlc.trace = 0;
        }
        if (smlc.trace < 99) {
            if (smlc.mode & 8) {
                if (rxCmd->kind != 17 && rxCmd->kind != 15 && rxCmd->kind != 7
                    && rxCmd->kind != 16) {
                    smlc.pending = 401;
                    smlc.trace = 99;
                    continue;
                }
            }
            switch (rxCmd->kind) {
            case 15:
                if ((rxCmd->flags & 2) && (rxCmd->opts & 32))
                    smlc.flags |= 1;
                break;
            case 17:
                break;
            case 21:
                ret = smlc_OnSync(rxCmd);
                break;
            case 16:
                ret = smlc_SyncHdr(rxCmd);
                break;
            case 25:
                ret = smlc_HdrStatus(rxCmd);
                break;
            case 7:
                ret = smlc_OnStatus((struct smlc_rxStatus *)rxCmd);
                break;
            case 22:
            case 23:
            case 24:
                ret = smlc_OnCmd(rxCmd);
                break;
            case 28:
            case 33:
            case 35:
                ret = smlc_LoadItems(rxCmd);
                break;
            default:
                smlc.pending = 501;
                break;
            }
            if (ret != 0)
                return ret;
            if (rxCmd->opts & 1)
                smlc.pending = 0;
            smlc.trace = 99;
        } else {
            if (smlc.pending != 0) {
                if (smlc.status != 0)
                    return 30;
                if (smlc.pending == 1)
                    ret = smlc_SendItemStatus(rxCmd);
                else
                    ret = smlc_SendStatus(rxCmd, smlc.pending);
                if (ret != 0) {
                    if (ret == 31) {
                        smlc_StartTimer(512);
                        return 1;
                    }
                    if (ret == 2)
                        smlc.pending = 0;
                    return ret;
                }
                smlc.pending = 0;
            }
            if (rxCmd->kind == 17 && (rxCmd->flags & 2))
                smlc.flags |= 0x400;
            wbxml_FreePkt((struct wbxml *)smlc.wbx, (struct wbxml_arena *)rxCmd);
            smlc.dev = 0;
        }
    }
    return 0;
}
