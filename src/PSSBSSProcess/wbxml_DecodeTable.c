/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "wbxml.h"

struct wbxml_rule {
    unsigned char type;
    unsigned char *arg;
    unsigned char skip;
    unsigned char kind;
};

int wbxml_DecodeTable(void *g, unsigned char kind)
{
    struct wbxml_rule *tab = g;
    int ret = 1;
    struct wbxml_in *saved;
    unsigned char i = wbxml_PopByte();

    for (; tab[i].type != 0; i++) {
        wbxml_g.cur->in = (struct wbxml_in *)((char *)wbxml_g.cur->in + tab[i].skip);
        switch (tab[i].type) {
        case 7:
            if (*(struct wbxml_in **)wbxml_g.cur->in != 0) {
                struct wbxml_rule *e;
                saved = wbxml_g.cur->in;
                e = &tab[i];
                wbxml_g.cur->in = *(struct wbxml_in **)wbxml_g.cur->in;
                ret = wbxml_DecodeTable(e->arg, e->kind);
                wbxml_g.cur->in = saved;
            }
            break;
        case 6:
            ret = wbxml_DecodeTable(tab[i].arg, tab[i].kind);
            break;
        case 1:
            if (tab[i].kind == 0xff)
                ret = wbxml_DecodeAttr(kind, *tab[i].arg);
            else
                ret = wbxml_DecodeAttr(tab[i].kind, *tab[i].arg);
            break;
        case 4:
            ret = wbxml_DecodeList(tab[i].arg, tab[i].kind);
            break;
        case 5:
            if (*(struct wbxml_in **)wbxml_g.cur->in != 0) {
                struct wbxml_rule *e;
                saved = wbxml_g.cur->in;
                e = &tab[i];
                wbxml_g.cur->in = *(struct wbxml_in **)wbxml_g.cur->in;
                ret = wbxml_DecodeList(e->arg, e->kind);
                wbxml_g.cur->in = saved;
            }
            break;
        case 2:
            ret = wbxml_OutTag(tab[i].kind, *tab[i].arg);
            break;
        case 3:
            if (*tab[i].arg != 1 || (((unsigned char *)wbxml_g.cur->buf)[21] & 2) != 0
                || ((unsigned char *)wbxml_g.cur->buf)[20] != kind)
                ret = wbxml_OutTag(kind, *tab[i].arg);
            break;
        case 8:
            ret = 1;
            if (*(int *)wbxml_g.cur->in == 1)
                ret = wbxml_OutTag(tab[i].kind, 2);
            break;
        default:
            ret = wbxml_types[wbxml_g.cur->type]->run(tab[i].type);
            break;
        }
        wbxml_g.cur->in = (struct wbxml_in *)((char *)wbxml_g.cur->in - tab[i].skip);
        if (ret == 0) {
            wbxml_PushByte(i);
            return 0;
        }
    }
    return 1;
}
