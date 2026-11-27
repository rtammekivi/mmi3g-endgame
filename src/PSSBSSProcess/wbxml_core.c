/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "wbxml.h"

struct wbxml *wbxml_SetCurrent(struct wbxml *t)
{
    struct wbxml *old = wbxml_g.cur;

    wbxml_g.cur = t;
    wbxml_g.sub = &t->sub;
    return old;
}

void wbxml_Init(struct wbxml *t, unsigned char type, void (*cb)(struct wbxml_ev *))
{
    struct wbxml *c;

    wbxml_SetCurrent(t);
    wbxml_g.cur->type = type;
    wbxml_g.cur->sp = 12;
    wbxml_g.cur->cb = cb;
    wbxml_OutInit(wbxml_types[type]->a, wbxml_types[type]->b, wbxml_Token);
    wbxml_g.cur->pos = 12;
    c = wbxml_g.cur;
    c->list.next = c->list.prev = &c->list;
    wbxml_g.cur = 0;
}

void *wbxml_Run(struct wbxml *t, int *empty)
{
    void *ret = 0;
    struct dl *n;

    wbxml_SetCurrent(t);
    if (wbxml_g.cur->flags & 2) {
        wbxml_g.cur->flags &= ~2;
        wbxml_Step();
    }
    n = wbxml_g.cur->list.next;
    while (n != &wbxml_g.cur->list) {
        struct wbxml_item *it = (struct wbxml_item *)n;

        if (it->done == it->len)
            n = n->next;
        else {
            if ((wbxml_g.cur->flags & 2) || t->saved != 0)
                break;
            it->done += FUN_080da84c(it->data + it->done, it->len - it->done);
            if (wbxml_g.sub->flags & 4)
                break;
        }
    }
    if (wbxml_g.sub->type == 9) {
        wbxml_g.cur->ev.type = 4;
        wbxml_g.cur->cb(&wbxml_g.cur->ev);
    }
    if (t->saved != 0) {
        ret = wbxml_g.cur->saved;
        wbxml_g.cur->saved = 0;
    }
    *empty = n == &wbxml_g.cur->list;
    wbxml_g.cur = 0;
    return ret;
}

void wbxml_SetAbort(unsigned char *p)
{
    p[0xe8] |= 4;
    p[0] |= 4;
}

void wbxml_FreePkt(struct wbxml *t, struct wbxml_arena *m)
{
    struct wbxml_chunk *c = m->head;
    struct wbxml_chunk *next;

    while (c != 0) {
        next = c->next;
        internStarRec_PAL_free(c);
        c = next;
    }
    if (m->kind == wbxml_types[t->type]->kind && (m->flags & 2)) {
        struct dl *n = t->list.next;

        for (;;) {
            if (n == &t->list || ((struct wbxml_item *)n)->done < ((struct wbxml_item *)n)->len)
                break;
            t->ev.type = 0;
            t->ev.u.item = n;
            n = n->next;
            dl_unlink(t->ev.u.item);
            t->cb(&t->ev);
        }
    }
    internStarRec_PAL_free(m);
}

void wbxml_Close(struct wbxml *t)
{
    wbxml_SetCurrent(t);
    if (t->buf != 0) {
        t->ev.type = 1;
        t->ev.u.item = t->buf;
        t->cb(&wbxml_g.cur->ev);
    }
    while (t->list.next != &t->list) {
        t->ev.type = 0;
        t->ev.u.item = dl_removeHead(&t->list);
        t->cb(&t->ev);
    }
    if (t->arena != 0)
        while (t->arena != t->frames[t->sp].arg)
            t->sp++;
    while (t->sp != 12) {
        wbxml_FreePkt(t, t->frames[t->sp].arg);
        t->sp++;
    }
    while (t->sub.list.next != &t->sub.list) {
        t->ev.type = 2;
        t->ev.u.item = dl_removeHead(&t->sub.list);
        t->cb(&t->ev);
    }
    t->buf = 0;
    t->sub.sp = 12;
    t->arena = 0;
    wbxml_OutFreeBuf();
    wbxml_g.cur = 0;
}

void wbxml_Queue(struct wbxml *t, struct dl *n)
{
    dl_insertTail(&t->list, n);
}

int wbxml_Decode(struct wbxml *t, void *buf)
{
    int ret;

    wbxml_SetCurrent(t);
    if (buf == 0) {
        if (wbxml_g.cur->buf != 0 && wbxml_Feed(wbxml_g.cur->buf) == 1)
            wbxml_g.cur->buf = 0;
        ret = wbxml_g.cur->buf == 0;
    } else {
        wbxml_g.cur->buf = buf;
        ret = wbxml_Feed(buf);
        if (ret == 1)
            wbxml_g.cur->buf = 0;
    }
    wbxml_g.cur = 0;
    return ret;
}

unsigned short wbxml_Count(struct wbxml *t, void *buf)
{
    unsigned short n;

    wbxml_SetCurrent(t);
    wbxml_g.cur->buf = buf;
    wbxml_g.sub->count = 0;
    wbxml_g.sub->flags |= 8;
    wbxml_Feed(buf);
    wbxml_g.sub->flags &= ~8;
    n = wbxml_g.sub->count;
    wbxml_g.cur->buf = 0;
    wbxml_g.cur = 0;
    return n;
}

void wbxml_QueueOut(struct wbxml *t, struct wbxml_item *it)
{
    struct wbxml *old = wbxml_SetCurrent(t);

    it->done = it->len = 0;
    dl_insertTail(&wbxml_g.sub->list, (struct dl *)it);
    wbxml_g.cur = old;
}

int wbxml_ArenaGrow(struct wbxml_arena *a, unsigned short size)
{
    struct wbxml_chunk *p = internStarRec_PAL_malloc((unsigned short)(size + 4));

    if (p == 0)
        return 0;
    FUN_081d5c7c(p, 0, (unsigned short)(size + 4));
    p->next = a->head;
    a->head = p;
    a->left = size;
    a->cur = (char *)(p + 1);
    return 1;
}

void *wbxml_ArenaAlloc(struct wbxml_arena *a, int size)
{
    unsigned int n = (size + 3) & 0xfffc;
    char *p;

    if (a->left < n && wbxml_ArenaGrow(a, n) == 0)
        return 0;
    p = a->cur;
    a->left -= n;
    a->cur = p + n;
    return p;
}

void *wbxml_ArenaAllocLink(struct wbxml_arena *a, unsigned short size, void **list)
{
    void *p = wbxml_ArenaAlloc(a, size);
    void **q;

    if (p == 0)
        return 0;
    q = list;
    while (q != 0) {
        if (*q == 0) {
            *q = p;
            break;
        }
        q = *q;
    }
    return p;
}

struct wbxml_arena *wbxml_PktAlloc(unsigned short hdr, unsigned short size)
{
    unsigned short n = hdr + size;
    struct wbxml_arena *p = internStarRec_PAL_malloc(n);

    if (p != 0) {
        FUN_081d5c7c(p, 0, n);
        p->cur = (char *)p + hdr;
        p->left = size;
        p->flags = 8;
    }
    return p;
}
