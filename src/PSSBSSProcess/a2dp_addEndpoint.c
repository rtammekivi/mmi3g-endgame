/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpdev.h"

struct a2dp_ep {
    char seid;
    int len;
    void *data;
    int f12;
};

struct a2dp_conn {
    int f0;
    int f4;
    int type;
    int seid;
    char addr[20];
    int f36;
    int f40;
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
int StarRec_LL_search(void *list, void *item, void *key, int (*cmp)(const char *, const char *)) __asm__("FUN_08047fe4");
int StarRec_LL_addLast(void *list, void *item) __asm__("FUN_080481a4");
void a2dp_connEvent(void *ev) __asm__("FUN_081da514");
int a2dp_connCreate(int *handle, void (*cb)(void *ev), void *ctx) __asm__("FUN_08202df0");
int a2dp_connRegister(int handle, int type, struct a2dp_ep *ep) __asm__("FUN_082052d8");

int a2dp_addEndpoint(int type, struct a2dp_ep ep) __asm__("FUN_081d945c");

int a2dp_aacSink = 0;

int a2dp_addEndpoint(int type, struct a2dp_ep ep)
{
    void *list = 0;
    struct a2dp_ep *item = 0;
    void *conns = 0;
    int ret = 0;
    int count = 0;
    struct a2dp_ep *e;
    struct a2dp_conn *c;
    int i;

    switch (type) {
    case 1:
        count = a2dp_count[1];
        list = a2dp_sinkList;
        conns = a2dp_sinkItems;
        break;
    case 0:
        count = a2dp_count[0];
        list = a2dp_srcList;
        conns = a2dp_srcItems;
        break;
    default:
        ret = 11;
    }
    if (count > 0) {
    if (StarRec_LL_search(list, &item, &ep, a2dp_cmpSeid) == 0)
        ret = 2;
    else if ((e = internStarRec_PAL_malloc(sizeof *e)) != 0 && (e->data = internStarRec_PAL_malloc(ep.len)) != 0) {
        e->seid = ep.seid;
        e->len = ep.len;
        e->f12 = ep.f12;
        StarRec_PAL_memcpy(e->data, ep.data, ep.len);
        StarRec_LL_addLast(list, e);
        for (i = 0; i < count; i++) {
            c = internStarRec_PAL_malloc(sizeof *c);
            c->type = type;
            c->f4 = 0;
            c->f0 = 0;
            c->f36 = 0;
            c->seid = e->seid;
            c->addr[0] = 0;
            if (a2dp_connCreate(&c->f4, a2dp_connEvent, c) != 0)
                ret = 13;
            else if (a2dp_connRegister(c->f4, type, e) != 0)
                ret = 21;
            else {
                StarRec_LL_addLast(conns, c);
                if (type == 0 && e->seid == 2)
                    a2dp_aacSink = 1;
            }
        }
    }
    } else
        ret = 13;
    return ret;
}
