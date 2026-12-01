/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcli.h"
#include "obexlink.h"

struct btcli_chEv {
    unsigned char code;
    char pad1[3];
    int status;
    unsigned short len;
    char pada[2];
    void *data;
};

void *StarRec_PAL_memset(void *d, int c, int n) __asm__("FUN_08047174");
char *btmgr_getLocalInfo(void) __asm__("FUN_08201c34");
int obex_linkAdd(struct obex_link *l, void (*cb)(void)) __asm__("FUN_081e7adc");
void btcli_nop(void) __asm__("FUN_0820c82c");
int obex_linkOpen(struct obex_link *l, const unsigned char *addr) __asm__("FUN_081e7c08");
int obex_linkSetTimeout(struct obex_link *l, const void *param, unsigned int ms) __asm__("FUN_081e8094");
int obex_linkSetF5d(struct obex_link *l, unsigned char v) __asm__("FUN_081e8168");
int obex_linkClose(struct obex_link *l) __asm__("FUN_081e7d80");
int bt_linkFree(void *l) __asm__("FUN_081e7bb8");
int bt_chMuxFlag(struct bt_ch *c) __asm__("FUN_081f42b0");
int btcli_release(struct btcli *c) __asm__("FUN_0820c9f0");
int bt_chFlowSet(void *c, void *arg, int later) __asm__("FUN_081f40ac");

void btcli_chEvent(struct bt_ch *ch, struct btcli_chEv *ev) __asm__("FUN_0820cce4");

void btcli_chEvent(struct bt_ch *ch, struct btcli_chEv *ev)
{
    struct btcli *c = ch->owner;
    struct btcli_uev uev;
    struct obex_link *l;
    char *info;
    unsigned char *lk;
    int r;

    StarRec_PAL_memset(&uev, 0, sizeof(uev));
    switch (ev->code) {
    case 2:
        if (ev->status == 0) {
            lk = (unsigned char *)c->link + 60;
            l = (struct obex_link *)c->pad18;
            info = btmgr_getLocalInfo();
            if (obex_linkAdd(l, btcli_nop) != 18) {
                if (obex_linkOpen(l, lk) != 0)
                    bt_linkFree(l);
                else if (obex_linkSetTimeout(l, info, *(unsigned int *)(info + 8)) != 0
                         || obex_linkSetF5d(l, info[12]) != 0) {
                    obex_linkClose(l);
                    bt_linkFree(l);
                }
            }
        }
        bt_chMuxFlag(ch);
        c->state = 4;
        uev.code = 0;
        btcli_notify(c, &uev, c->ctx);
        break;
    case 5:
        uev.code = 5;
        uev.a = ev->data;
        *(void **)&uev.b = (void *)(unsigned int)ev->len;
        r = btcli_notify(c, &uev, c->ctx);
        switch (r) {
        case 0:
            StarRec_PAL_memset(&uev, 0, sizeof(uev));
            uev.code = 6;
            btcli_notify(c, &uev, c->ctx);
            break;
        case 1:
            bt_chFlow(ch, 1);
            break;
        }
        break;
    case 4:
        l = (struct obex_link *)c->pad18;
        obex_linkClose(l);
        bt_linkFree(l);
        if (c->state == 2)
            uev.code = 1;
        else
            uev.code = 2;
        btcli_notify(c, &uev, c->ctx);
        { register int s __asm__("r2") = 3; c->state = s; }
        btcli_release(c);
        break;
    case 6:
        uev.code = 3;
        btcli_notify(c, &uev, c->ctx);
        break;
    case 8:
        bt_chFlowSet(ch, ev->data, 0);
        break;
    case 3:
    case 7:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
        break;
    default:
        return;
    }
}
