/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "simap.h"

struct simap_addr simap_str2addr(const char *s) __asm__("FUN_081e981c");
int simap_lnkOpen(struct simap *p, struct simap_addr *addr, unsigned char *req, int *link) __asm__("FUN_081f0514");
int simap_lnkDrop(struct simap *p, int link) __asm__("FUN_081f077c");
int simap_lnkRelease(struct simap *p, int link, int reason, int b) __asm__("FUN_081f0674");
int simap_queueCancel(void *q) __asm__("FUN_08225cfc");
int simap_disconnect(struct simap *p) __asm__("FUN_0821129c");
int simap_connect(struct simap *p, const char *addr) __asm__("FUN_08211678");
int simap_close(struct simap *p) __asm__("FUN_0821173c");

static inline int simap_open(struct simap *p, struct simap_addr *a)
{
    int ret = 0;
    int r;
    struct simap_req req;
    struct simap_ev ev;

    req.type = 0;
    req.f1 = 0;
    req.f2 = 0;
    r = simap_lnkOpen(p, a, 0, &p->link);
    switch (r) {
    case 0:
        ev.code = 7;
        ev.reason = 0;
        ev.p = p;
        ev.link = p->link;
        simap_handler(&ev);
        break;
    case 2:
        break;
    default:
        ret = 5;
        p->state = 1;
        break;
    }
    return ret;
}

int simap_connect(struct simap *p, const char *addr)
{
    int ret = 0;
    struct simap_addr a;

    if (p == 0)
        return 3;
    if (addr == 0)
        return 3;
    a = simap_str2addr(addr);
    if (p->state == 1) {
        p->state = 2;
        ret = simap_open(p, &a);
    } else if (p->state != 2 && p->state != 4)
        ret = 5;
    return ret;
}

int simap_close(struct simap *p)
{
    int ret = 0;
    int r;

    if (p == 0)
        return 3;
    p->f474 = 3;
    p->f478 = 22;
    switch (p->state) {
    case 1:
        simap_notify(p);
        break;
    case 2:
        p->state = 5;
        if (simap_lnkDrop(p, p->link) != 0)
            ret = 5;
        else {
            p->state = 1;
            simap_notify(p);
        }
        break;
    case 3:
        p->state = 5;
        simap_disconnect(p);
        break;
    case 4:
        ret = 5;
        if (simap_lnkRelease(0, p->link, 19, 1) == 0) {
            ret = 0;
            p->state = 5;
        }
        break;
    case 5:
        break;
    case 6:
        p->state = 5;
        r = simap_queueCancel(p->f10);
        if (r != 2 && r != 11 && r != 19)
            ret = 5;
        break;
    }
    return ret;
}
