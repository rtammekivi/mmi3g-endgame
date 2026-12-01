/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"
#include "obsrv.h"

struct irmc_req {
    int op;
    int a;
    int b;
    int c;
};

int bt_parseAddr(const char *s, void *addr) __asm__("FUN_082022e4");
int obsrv_connect(struct obsrv *p, const void *addr) __asm__("FUN_0820ecec");
int obsrv_put3(struct obsrv *p, int a, int b, int c) __asm__("FUN_0820fde8");
int obsrv_put4(struct obsrv *p, int a, int b, int c, void *d) __asm__("FUN_0820fd38");
int obsrv_setPath(struct obsrv *p, const char *name) __asm__("FUN_0820edc8");
int obsrv_pullPb(struct obsrv *p, int name, void *info) __asm__("FUN_0820f934");
int obsrv_pullList(struct obsrv *p, int name, void *info) __asm__("FUN_0820fa40");
int obsrv_pullVcard(struct obsrv *p, int name, void *info) __asm__("FUN_0820fbb4");
int obsrv_getPath(struct obsrv *p, int name) __asm__("FUN_0820fc80");
int obsrv_pullEntry(struct obsrv *p, int name, int b) __asm__("FUN_0820f7c0");

int irmc_ctl(struct bt_ioh *h, struct irmc_req *r) __asm__("FUN_081de450");

int irmc_ctl(struct bt_ioh *h, struct irmc_req *r)
{
    int ret = 1;
    struct obsrv **c;
    unsigned char addr[8];

    if (h == 0)
        return -1;
    if (r == 0)
        return -1;
    c = h->handler;
    {
        register struct irmc_req *r2 __asm__("r2") = r;
        switch (r->op) {
        case 0:
            if (bt_parseAddr((const char *)r->a, addr) != 0 || obsrv_connect(*c, addr) != 0)
                ret = -1;
            break;
        case 1:
            if (obsrv_disconnect(*c) != 0)
                ret = -1;
            break;
        case 2:
            if (obsrv_put3(*c, r->a, r2->b, r2->c) != 0)
                ret = -1;
            break;
        case 3:
            if (obsrv_resume(*c) != 0)
                ret = -1;
            break;
        case 4:
            if (obsrv_put4(*c, r->a, r2->b, r2->c, 0) != 0)
                ret = -1;
            break;
        case 5:
            if (obsrv_setPath(*c, (const char *)r->a) != 0)
                ret = -1;
            break;
        case 6:
            if (obsrv_abort(*c) != 0)
                ret = -1;
            break;
        case 7:
            if (obsrv_pullPb(*c, r->a, &r2->b) != 0)
                ret = -1;
            break;
        case 8:
            if (obsrv_pullList(*c, r->a, &r2->b) != 0)
                ret = -1;
            break;
        case 9:
            if (obsrv_pullVcard(*c, r->a, &r2->b) != 0)
                ret = -1;
            break;
        case 10:
            if (obsrv_getPath(*c, r->a) != 0)
                ret = -1;
            break;
        case 11:
            if (obsrv_pullEntry(*c, r->a, r2->b) != 0)
                ret = -1;
            break;
        }
    }
    return ret;
}
