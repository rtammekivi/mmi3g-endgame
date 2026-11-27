/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "wbxml.h"

static struct wbxml_chunk *wbxml_GrowCur(unsigned short size)
{
    if (wbxml_ArenaGrow(wbxml_g.cur->arena, size) == 0) {
        wbxml_g.cur->flags |= 2;
        wbxml_OutAbort();
        return 0;
    }
    return wbxml_g.cur->arena->head;
}

static void wbxml_Append(struct wbxml_in *p)
{
    struct wbxml_in *s = &wbxml_g.sub->str;

    if (wbxml_g.sub->str.type == 4 && s->len != 0 && s->data[s->len - 1] == 0)
        s->len--;
    if (p->len != 0) {
        if (wbxml_GrowCur((s->len + p->len + 4) & 0xfffc) != 0) {
            struct wbxml_arena *a;
            char *d;

            FUN_081d5c38(wbxml_g.cur->arena->cur, p->data, p->len);
            FUN_081d5c38(wbxml_g.cur->arena->cur + p->len, s->data, s->len);
            a = wbxml_g.cur->arena;
            d = a->cur;
            p->data = d;
            p->len += s->len;
            a->cur = d + p->len + 1;
            a->left = a->left - p->len - 1;
        }
    } else {
        p->data = s->data;
        p->len = s->len;
    }
}

void wbxml_Pop(void)
{
    struct wbxml *t;

    wbxml_g.cur->sp++;
    t = wbxml_g.cur;
    if (t->arena == 0 && t->sp <= 11)
        t->arena = t->frames[t->sp].arg;
}

void *wbxml_Alloc(int size)
{
    void *p = wbxml_ArenaAlloc(wbxml_g.cur->arena, (size + 3) & 0xfffc);

    if (p == 0) {
        wbxml_g.cur->flags |= 2;
        wbxml_OutAbort();
        return 0;
    }
    return p;
}

void *wbxml_AllocLink(int size, void *x)
{
    void *p = wbxml_ArenaAllocLink(wbxml_g.cur->arena, (size + 3) & 0xfffc, x);

    if (p == 0) {
        wbxml_g.cur->flags |= 2;
        wbxml_OutAbort();
        return 0;
    }
    return p;
}

void wbxml_Concat(struct wbxml_in *p)
{
    switch (wbxml_g.cur->state) {
    case 2:
    case 6:
        wbxml_Append(p);
        break;
    case 3:
    case 7:
        if (wbxml_g.sub->str.type == 3 && p->data != 0)
            p->data[p->len] = 0;
        break;
    case 4:
    case 5:
        break;
    }
}

void wbxml_ConcatAt4(char *p)
{
    wbxml_Concat((struct wbxml_in *)(p + 4));
}

void *wbxml_NewPkt(int size)
{
    void *p = wbxml_PktAlloc((size + 3) & 0xfffc, 0);

    if (p == 0) {
        wbxml_g.cur->flags |= 2;
        wbxml_OutAbort();
        return 0;
    }
    return p;
}

void wbxml_Push(void (*fn)(void *), void *arg)
{
    struct wbxml *t;

    wbxml_g.cur->sp--;
    t = wbxml_g.cur;
    t->frames[t->sp].fn = fn;
    t->frames[t->sp].arg = arg;
    t->frames[t->sp].level = t->level;
}

void wbxml_Repeat(void *arg)
{
    if (wbxml_g.cur->state == 1)
        wbxml_Push(wbxml_Repeat, 0);
}

void wbxml_Step(void)
{
    struct wbxml *t = wbxml_g.cur;

    if (t->level == 0xff)
        wbxml_Repeat(0);
    else if (t->arena == 0) {
        t->arena = wbxml_types[t->type]->newArena();
        return;
    } else
        t->frames[t->sp].fn(t->frames[t->sp].arg);
    {
        struct wbxml *c = wbxml_g.cur;

        if (c->state == 3 && !(c->flags & 2) && c->frames[c->sp].level == c->level)
            wbxml_Pop();
    }
}

void wbxml_Token(unsigned char c)
{
    if (c == 12) {
        wbxml_g.cur->ev.type = 2;
        wbxml_g.cur->ev.u.item = wbxml_OutTakeItem();
        wbxml_g.cur->cb(&wbxml_g.cur->ev);
        return;
    }
    wbxml_g.cur->state = c;
    if ((unsigned int)(c - 1) <= 2)
        wbxml_g.cur->level = wbxml_OutFindTag();
    wbxml_Step();
}

void wbxml_Suspend(void)
{
    struct wbxml *t = wbxml_g.cur;

    t->saved = t->arena;
    t->arena = 0;
    wbxml_OutAbort();
}
