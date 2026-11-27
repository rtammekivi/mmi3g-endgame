/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"

void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void obsrv_event(void *ev) __asm__("FUN_0820f0f4");
int obex_srvCreate(struct obsrv *p, struct obsrv_ops *ops) __asm__("FUN_0822374c");
int obsrv_destroy(struct obsrv **pp) __asm__("FUN_0820ef10");
int obsrv_create(struct obsrv **pp, int (*cb)(struct obsrv_ev *ev, void *ctx), unsigned int kind, void *ctx) __asm__("FUN_0820ef80");

int obsrv_create(struct obsrv **pp, int (*cb)(struct obsrv_ev *ev, void *ctx), unsigned int kind, void *ctx)
{
    int err = 0;

    if (pp == 0)
        return 3;
    if (*pp != 0)
        return 3;
    if (cb == 0)
        return 3;
    if (kind >= 4)
        return 3;
    *pp = internStarRec_PAL_malloc(sizeof(struct obsrv));
    if (*pp == 0)
        err = 4;
    else {
        switch (kind) {
        case 0:
            (*pp)->type = 2;
            break;
        case 1:
            (*pp)->type = 6;
            break;
        case 2:
            (*pp)->type = 1;
            break;
        case 3:
            (*pp)->type = 0;
            break;
        }
        (*pp)->f8 = 0;
        (*pp)->event = obsrv_event;
        (*pp)->f0c = 2;
        (*pp)->f0d = 0;
        (*pp)->state = 1;
        (*pp)->f6c = 0;
        (*pp)->busy = 0;
        (*pp)->cb = cb;
        (*pp)->ctx = ctx;
        (*pp)->ev.code = 0;
        (*pp)->conn.op = 0;
        (*pp)->kind = kind;
        (*pp)->st = 2;
        StarRec_PAL_memset((*pp)->fb0, 0, sizeof((*pp)->fb0));
        (*pp)->fc4 = 0;
        StarRec_PAL_memset((*pp)->fc8, 0, sizeof((*pp)->fc8));
        StarRec_PAL_memset((*pp)->fdc, 0, sizeof((*pp)->fdc));
        StarRec_PAL_memset((*pp)->fec, 0, sizeof((*pp)->fec));
        StarRec_PAL_memset((*pp)->ffd, 0, sizeof((*pp)->ffd));
        StarRec_PAL_memset((*pp)->f112, 0, sizeof((*pp)->f112));
        StarRec_PAL_memset((*pp)->f128, 0, sizeof((*pp)->f128));
        StarRec_PAL_memset((*pp)->f228, 0, 0x18);
        if (obex_srvCreate(*pp, &obsrv_ops) != 0)
            err = 5;
        if (err != 0)
            obsrv_destroy(pp);
    }
    return err;
}
