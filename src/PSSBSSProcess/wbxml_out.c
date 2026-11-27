/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "wbxml.h"

void wbxml_OutInit(struct wbxml_tag *tags, void *ctx, void (*fn)(unsigned char)) __asm__("FUN_080da264");
void wbxml_OutInit(struct wbxml_tag *tags, void *ctx, void (*fn)(unsigned char))
{
    struct wbxml_sub *s;

    wbxml_g.sub->sp = 12;
    wbxml_g.sub->type = 1;
    wbxml_g.sub->done = 1;
    s = wbxml_g.sub;
    s->tags = tags;
    s->fn = fn;
    s->ctx = ctx;
    {
        struct dl *l = &s->list;
        l->next = l->prev = l;
    }
}

void wbxml_OutFreeBuf(void) __asm__("FUN_080da2a0");
void wbxml_OutFreeBuf(void)
{
    if (wbxml_g.sub->buf)
        internStarRec_PAL_free(wbxml_g.sub->buf);
    wbxml_g.sub->buf = 0;
    wbxml_g.sub->tags = 0;
}

void wbxml_OutAbort(void) __asm__("FUN_080da2d8");
void wbxml_OutAbort(void)
{
    wbxml_g.sub->flags |= 4;
}

unsigned char wbxml_OutPeek(void) __asm__("FUN_080da2f8");
unsigned char wbxml_OutPeek(void)
{
    struct wbxml_sub *s = wbxml_g.sub;

    if (s->sp == 12) {
        s->type = 9;
        return 4;
    }
    s->page = s->stack[s->sp].page;
    return wbxml_g.sub->stack[wbxml_g.sub->sp].tag;
}

int wbxml_OutPop(void) __asm__("FUN_080da344");
int wbxml_OutPop(void)
{
    struct wbxml_sub *s = wbxml_g.sub;

    if (s->sp == 12) {
        s->type = 9;
        return 0;
    }
    s->page = s->stack[s->sp].page;
    wbxml_g.sub->tag = wbxml_g.sub->stack[wbxml_g.sub->sp].tag;
    wbxml_g.sub->sp++;
    if (wbxml_g.sub->sp == 12) {
        wbxml_g.sub->type = 1;
        if (wbxml_g.sub->buf) {
            internStarRec_PAL_free(wbxml_g.sub->buf);
            wbxml_g.sub->buf = 0;
        }
    }
    return 1;
}

int wbxml_OutPush(void) __asm__("FUN_080da3d4");
int wbxml_OutPush(void)
{
    struct wbxml_sub *s = wbxml_g.sub;

    if (s->sp == 0) {
        s->type = 9;
        return 0;
    }
    s->sp--;
    wbxml_g.sub->stack[wbxml_g.sub->sp].tag = wbxml_g.sub->tag;
    wbxml_g.sub->stack[wbxml_g.sub->sp].page = wbxml_g.sub->page;
    return 1;
}

void wbxml_OutStartTag(void) __asm__("FUN_080da430");
void wbxml_OutStartTag(void)
{
    if (wbxml_g.sub->attr == 0) {
        struct wbxml_sub *s;
        signed char t;

        if (!wbxml_OutPush())
            return;
        wbxml_g.sub->fn(1);
        s = wbxml_g.sub;
        t = s->tag;
        if (t < 0) {
            s->attr = 1;
        } else if (!(t & 64)) {
            s->fn(3);
            wbxml_OutPop();
        }
    }
    wbxml_g.sub->type = 7;
}

unsigned char wbxml_OutFindTag(void) __asm__("FUN_080da4a0");
unsigned char wbxml_OutFindTag(void)
{
    unsigned char t = wbxml_OutPeek() & 63;
    struct wbxml_sub *s = wbxml_g.sub;
    struct wbxml_tag *tags = s->tags;
    unsigned char i;

    for (i = 0; tags[i].page; i++)
        if (tags[i].page == (unsigned char)(s->page | 32) && tags[i].tag == t)
            return i;
    return 0xff;
}

int wbxml_OutWrite(char *src, unsigned short n, int all) __asm__("FUN_080da504");
int wbxml_OutWrite(char *src, unsigned short n, int all)
{
    unsigned short total = 0;

    if (wbxml_g.sub->flags & 8) {
        wbxml_g.sub->count += n;
        return n;
    }
    while (wbxml_g.sub->list.next != &wbxml_g.sub->list && n) {
        struct wbxml_item *it = (struct wbxml_item *)wbxml_g.sub->list.next;
        unsigned short avail = it->size - it->len;

        if (avail == 0 || (n > avail && all)) {
            wbxml_g.sub->fn(12);
        } else {
            unsigned short w = n > avail ? avail : n;

            FUN_081d5c38(it->data + it->len, src, w);
            src += w;
            it->len += w;
            n -= w;
            total += w;
        }
    }
    return total;
}

static unsigned char wbxml_MbUInt(unsigned char *p, unsigned int v)
{
    unsigned char cnt = 0, m;
    unsigned int t = v;

    if (v == 0)
        return 1;
    while (t) {
        t >>= 7;
        cnt++;
    }
    m = cnt;
    while (cnt-- != 0)
        *p++ = (v >> (7 * cnt)) | 0x80;
    p--;
    *p &= 0x7f;
    return m;
}

int wbxml_OutOpaque(unsigned char kind, unsigned short len) __asm__("FUN_080da5dc");
int wbxml_OutOpaque(unsigned char kind, unsigned short len)
{
    unsigned char buf[8];
    unsigned char n;

    if (kind == 3) {
        buf[0] = 0xc3;
        n = wbxml_MbUInt(buf + 1, len) + 1;
    } else {
        buf[0] = 3;
        n = 1;
    }
    return wbxml_OutWrite((char *)buf, n, 1) != 0;
}

int wbxml_OutTag(unsigned char idx, unsigned char how) __asm__("FUN_080da674");
int wbxml_OutTag(unsigned char idx, unsigned char how)
{
    unsigned char buf[4];
    unsigned char *p;
    unsigned char page;

    if (!(wbxml_g.sub->flags & 8) && wbxml_g.sub->done == 1) {
        if (!wbxml_OutWrite(wbxml_g.sub->ctx, 35, 1))
            return 0;
        wbxml_g.sub->done = 8;
    }
    page = wbxml_g.sub->tags[idx].page & 15;
    p = buf;
    if (page != wbxml_g.sub->curpage) {
        *p++ = 0;
        *p++ = page;
    }
    switch (how) {
    case 0:
        *p++ = wbxml_g.sub->tags[idx].tag | 64;
        break;
    case 1:
        *p++ = how;
        break;
    case 2:
        *p++ = wbxml_g.sub->tags[idx].tag;
        break;
    }
    if (!wbxml_OutWrite((char *)buf, p - buf, 1))
        return 0;
    wbxml_g.sub->curpage = page;
    return 1;
}

void *wbxml_OutTakeItem(void) __asm__("FUN_080da758");
void *wbxml_OutTakeItem(void)
{
    struct wbxml_item *it = (struct wbxml_item *)wbxml_g.sub->list.next;

    if (&it->link != &wbxml_g.sub->list && it->len) {
        dl_removeHead(&wbxml_g.sub->list);
        return it;
    }
    return 0;
}

int wbxml_InMbUInt(void) __asm__("FUN_080da798");
int wbxml_InMbUInt(void)
{
    while (wbxml_g.sub->left) {
        struct wbxml_sub *s = wbxml_g.sub;

        s->val <<= 7;
        s->val += *s->in & 127;
        s->left--;
        if (!(*s->in++ & 0x80)) {
            s->type = 7;
            return 1;
        }
    }
    return 0;
}

void wbxml_InExt(void) __asm__("FUN_080da7f0");
void wbxml_InExt(void)
{
    switch (wbxml_g.sub->tag) {
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x80:
    case 0x81:
    case 0x82:
        wbxml_InMbUInt();
        break;
    case 0xc0:
    case 0xc1:
    case 0xc2:
        wbxml_g.sub->type = 7;
        break;
    }
}
