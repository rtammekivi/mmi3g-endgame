/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "wbxml.h"

void wbxml_PushByte(unsigned char c)
{
    struct wbxml *t;

    wbxml_g.cur->pos--;
    t = wbxml_g.cur;
    t->stack[t->pos] = c;
}

int wbxml_DecodeOpaque(unsigned char kind)
{
    struct wbxml_in *in = wbxml_g.cur->in;
    unsigned short off;
    int n;
    int v = wbxml_PopByte() << 8;
    int w;

    v += wbxml_PopByte();
    off = v;

    if (off == 0) {
        if (kind == 4 && in->data[in->len - 1] != 0)
            kind = 3;
        if (wbxml_OutOpaque(kind, in->len) == 0)
            return 0;
        off = 1;
    }
    n = wbxml_OutWrite(in->data + off - 1, in->len - off + 1, 0);
    if (n == in->len - off + 1)
        return 1;
    w = n + off;
    wbxml_PushByte(w);
    wbxml_PushByte(w >> 8);
    return 0;
}

int wbxml_DecodeAttr(unsigned char kind, unsigned char k2)
{
    unsigned char st;

    if (wbxml_g.cur->in->len == 0)
        return 1;
    st = wbxml_PopByte();
    do {
        int r;
        switch (st) {
        case 0:
            r = wbxml_OutTag(kind, 0);
            break;
        case 1:
            r = wbxml_DecodeOpaque(k2);
            break;
        case 2:
            r = wbxml_OutTag(kind, 1);
            break;
        default:
            return 1;
        }
        st++;
        if (r == 0) {
            wbxml_PushByte(st - 1);
            return 0;
        }
    } while (1);
}
