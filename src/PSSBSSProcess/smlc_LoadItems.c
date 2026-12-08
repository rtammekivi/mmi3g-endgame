/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
unsigned short bt_os_strlen(const char *s) __asm__("FUN_081d5cac");
void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

int smlc_LoadItems(struct smlc_dev *d) __asm__("FUN_080d9ce8");

int smlc_LoadItems(struct smlc_dev *d)
{
    struct smlc_node *p = 0;
    struct smlc_sess *e;

    if (smlc.trace == 0) {
        bt_memset(smlc.op.area, 0, 64);
        smlc.op.kind = d->kind;
        switch (d->kind) {
        case 28:
        case 33:
            smlc.sess = d->items;
            smlc.meta = d->meta;
            break;
        case 25:
            smlc.meta = 0;
            smlc.sess = d->mapItems;
            break;
        default:
            smlc.pending = 501;
            return 0;
        }
        if (smlc.sess == 0) {
            smlc.pending = 400;
            return 0;
        }
        if (smlc.sess->next != 0) {
            unsigned short n = 0;

            for (e = smlc.sess->next; e != 0; )
                n += sizeof(struct smlc_node);
            {
                struct smlc_node *q = internStarRec_PAL_malloc(n);
                p = q;
                if (q == 0)
                    return 12;
                __asm__ ("" : "+r" (p));
                smlc.op.node.next = q;
            }
            if (smlc.sess->next->next != 0) {
                for (p++; smlc.sess->next != 0; p = p->next)
                    p->next = p + 1;
            }
        }
        smlc.trace++;
        p = &smlc.op.node;
    }
    while (smlc.sess != 0) {
        if (smlc.trace == 1) {
            if (smlc.sess->src != 0)
                p->src = smlc.sess->src->uri;
            if (smlc.sess->tgt != 0)
                p->tgt = smlc.sess->tgt->uri;
            if (smlc.sess->meta != 0 && smlc.sess->meta->format != 0)
                p->format = smlc.sess->meta->format;
            else if (smlc.meta != 0)
                p->format = smlc.meta->format;
            if (smlc.sess->meta != 0 && smlc.sess->meta->type != 0)
                p->mtype = smlc.sess->meta->type;
            else if (smlc.meta != 0)
                p->mtype = smlc.meta->type;
            smlc.trace = 3;
            switch (smlc.sess->type) {
            case 0:
                break;
            case 2:
                p->type = 2;
                e = smlc.sess;
                p->data = e->data;
                p->len = bt_os_strlen(e->data) + 1;
                break;
            default:
                p->type = 1;
                p->data = smlc.sess->data;
                p->len = smlc.sess->len;
                break;
            }
        }
        if (smlc.trace == 3) {
            smlc.trace = 1;
            p = p->next;
            smlc.sess = smlc.sess->next;
        }
    }
    if (smlc.trace == 1) {
        smlc.trace++;
        smlc_Notify(3, 200);
    }
    if (smlc.pending == 0)
        return 2;
    if (smlc.op.node.next != 0)
        internStarRec_PAL_free(smlc.op.node.next);
    return 0;
}
