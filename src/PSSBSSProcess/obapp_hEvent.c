/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"

struct obapp_hev {
    unsigned char code;
    unsigned char kind;
    unsigned char f2[2];
    struct obsrv *p;
};

int obex_srvRespond(struct obsrv *p, int code) __asm__("FUN_08223570");
int obex_srvAccept(struct obsrv *p) __asm__("FUN_0822482c");
void obapp_hEvent(struct obapp_hev *ev) __asm__("FUN_082259ac");

void obapp_hEvent(struct obapp_hev *ev)
{
    if (ev->kind == 6 || ev->kind == 4) {
        if (ev->code == 1)
            obex_srvRespond(ev->p, 0x43);
        if (ev->code == 2)
            obex_srvAccept(ev->p);
    } else if ((unsigned char)(ev->code - 3) > 1)
        ev->p->event(ev);
}
