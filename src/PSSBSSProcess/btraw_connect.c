/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btraw.h"

int bt_parseAddr(const char *s, void *addr) __asm__("FUN_082022e4");
int btraw_lnkOpen(struct btraw *c, void *addr, unsigned char *req, int *link) __asm__("FUN_081f0514");
int btraw_rfSend(struct btraw_frame *f, int a) __asm__("FUN_081f86f8");
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n) __asm__("FUN_08048e38");
int btraw_connect(struct btraw *c, const char *addr) __asm__("FUN_082107d4");
static inline struct btraw_frame *btraw_getBuf(struct btraw *c)
{
    struct btraw_frame *f;

    if (c->buf != 0)
        return 0;
    f = internStarRec_PAL_calloc(1, sizeof(struct btraw_frame));
    if (f == 0)
        return 0;
    c->buf = f;
    f->owner = c;
    return f;
}

int btraw_send(struct btraw *c, unsigned int type, void *data, unsigned short len) __asm__("FUN_08210858");
int btraw_wordsDup(const void *src, unsigned int size, struct btraw_words **out) __asm__("FUN_08210910");
int btraw_wordsFree(struct btraw_words **pp) __asm__("FUN_082109ac");
int btraw_addrDup(const void *src, void **out) __asm__("FUN_082109ec");
int btraw_peerDup(const struct btraw_peer *src, struct btraw_peer **out) __asm__("FUN_08210a44");
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");

int btraw_connect(struct btraw *c, const char *addr)
{
    int ret = 0;
    int r;
    unsigned char a[8];
    struct btraw_lev ev;

    if (c == 0)
        return 3;
    if (addr == 0)
        return 3;
    if (bt_parseAddr(addr, a) != 0)
        ret = 3;
    else {
        c->state = 1;
        r = btraw_lnkOpen(c, a, 0, &c->link);
        switch (r) {
        case 0:
            ev.code = 7;
            ev.reason = 0;
            ev.c = c;
            btraw_event(&ev);
            break;
        case 2:
            break;
        default:
            c->state = 0;
            ret = 5;
            break;
        }
    }
    return ret;
}

int btraw_send(struct btraw *c, unsigned int type, void *data, unsigned short len)
{
    int ret = 0;
    struct btraw_frame *f;

    if (c == 0)
        return 3;
    if (c->state != 2)
        ret = 5;
    else {
        f = btraw_getBuf(c);
        if (f == 0)
            ret = 5;
        else {
            f->link = c->link;
            switch (type) {
            case 2:
                f->type = type;
                break;
            case 4:
                f->type = type;
                break;
            case 6:
                f->type = type;
                break;
            }
            f->data = data;
            f->len = len;
            f->event = btraw_event;
            if (btraw_rfSend(f, 0) != 2) {
                ret = 5;
                btraw_freeBuf(c);
            } else
                c->f24 = type;
        }
    }
    return ret;
}

int btraw_wordsDup(const void *src, unsigned int size, struct btraw_words **out)
{
    int ret = 0;
    struct btraw_words *l;

    if (src == 0)
        return 3;
    if (out == 0)
        return 3;
    if (*out != 0)
        return 3;
    if (size & 3)
        ret = 5;
    else {
        l = internStarRec_PAL_calloc(1, sizeof(struct btraw_words));
        *out = l;
        if (l == 0)
            ret = 4;
        else {
            l->n = size >> 2;
            l->data = 0;
            if (l->n != 0) {
                l->data = internStarRec_PAL_calloc(l->n, 4);
                if ((*out)->data == 0) {
                    internStarRec_PAL_free(*out);
                    *out = 0;
                    ret = 4;
                } else
                    StarRec_PAL_memcpy((*out)->data, src, size);
            }
        }
    }
    return ret;
}

int btraw_wordsFree(struct btraw_words **pp)
{
    int ret = 0;

    if (pp == 0)
        return 3;
    if (*pp != 0) {
        internStarRec_PAL_free((*pp)->data);
        (*pp)->data = 0;
        internStarRec_PAL_free(*pp);
        *pp = 0;
    }
    return ret;
}

int btraw_addrDup(const void *src, void **out)
{
    int ret = 0;
    void *p;

    if (src == 0)
        return 3;
    if (out == 0)
        return 3;
    if (*out != 0)
        return 3;
    p = internStarRec_PAL_calloc(1, 20);
    *out = p;
    if (p == 0)
        ret = 5;
    else
        memcpy(p, src, 20);
    return ret;
}

int btraw_peerDup(const struct btraw_peer *src, struct btraw_peer **out)
{
    int ret = 0;
    struct btraw_peer *p;

    if (src == 0)
        return 3;
    if (out == 0)
        return 3;
    if (*out != 0)
        return 3;
    p = internStarRec_PAL_calloc(1, sizeof(struct btraw_peer));
    *out = p;
    if (p == 0)
        ret = 4;
    else if (btraw_addrDup(src->addr, &p->addr) != 0) {
        internStarRec_PAL_free(*out);
        *out = 0;
        ret = 5;
    } else
        (*out)->n = src->n;
    return ret;
}
