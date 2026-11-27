/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "wbxml.h"

struct wbxml_arena *wbxml_NewElement(void)
{
    void (*fn)(void *);
    int size;
    struct wbxml_arena *p;

    switch (wbxml_g.cur->level) {
    case 7:
        fn = (void (*)(void *))wbxml_El7;
        size = 88;
        break;
    case 15:
        fn = (void (*)(void *))wbxml_El15;
        size = 28;
        break;
    case 16:
        fn = (void (*)(void *))wbxml_El16;
        size = 108;
        break;
    case 17:
        fn = (void (*)(void *))wbxml_El17;
        size = 28;
        break;
    case 21:
        fn = (void (*)(void *))wbxml_El21;
        size = 76;
        break;
    case 22:
    case 23:
    case 24:
    case 42:
        fn = (void (*)(void *))wbxml_El22;
        size = 52;
        break;
    case 25:
        fn = (void (*)(void *))wbxml_El25;
        size = 60;
        break;
    case 28:
    case 33:
        fn = (void (*)(void *))wbxml_El28;
        size = 56;
        break;
    default:
        fn = (void (*)(void *))wbxml_ElDefault;
        size = 36;
        break;
    }
    p = wbxml_NewPkt(size);
    if (p != 0) {
        p->kind = wbxml_g.cur->level;
        p->flags = 1;
        wbxml_Push(fn, p);
    }
    wbxml_g.cur->arena = p;
    return p;
}
