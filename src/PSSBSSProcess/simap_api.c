/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "simap.h"

struct simap_cfg {
    int (*cb)(void *p, void *arg);
    void *arg;
};

struct simap_req2 {
    unsigned int cmd;
    int len;
    void *data;
};

struct simap_evCfg {
    void (*cb)(void *p, int a);
};

extern void *simap_appCtx __asm__("d_083d3548");

struct simap_h *simap_hAlloc(void) __asm__("FUN_081d8190");
void simap_hFree(struct simap_h *h) __asm__("FUN_081d81f8");
int simap_shutdown(void) __asm__("FUN_08211318");
struct simap *simap_create(void) __asm__("FUN_08211334");
int simap_destroy(struct simap **pp) __asm__("FUN_082113e0");
int simap_close(struct simap *p) __asm__("FUN_0821173c");
int simap_setAppCtx(void *ctx) __asm__("FUN_08211b4c");
int simap_stop(void) __asm__("FUN_08211b6c");
struct simap_h *simap_open(void *a, struct simap_cfg *cfg) __asm__("FUN_08211b90");
int simap_hClose(struct simap_h *h) __asm__("FUN_08211bf0");
int simap_send(void *q, void *ch, void *data, unsigned short len) __asm__("FUN_082266b4");
int simap_connect(struct simap *p, const char *addr) __asm__("FUN_08211678");
int simap_credit(struct simap *p) __asm__("FUN_08211854");
void *simap_evCbSet(void (*cb)(void *p, int a)) __asm__("FUN_0821180c");
int simap_evCbClear(void *h) __asm__("FUN_08211830");
int simap_ioctl(struct simap_h *h, struct simap_req2 *req) __asm__("FUN_08211c58");
struct simap_h *simap_evOpen(void *a, struct simap_evCfg *cfg) __asm__("FUN_08211d08");
int simap_evClose(struct simap_h *h) __asm__("FUN_08211d50");

int simap_setAppCtx(void *ctx)
{
    if (ctx == 0)
        return 3;
    simap_appCtx = ctx;
    return 0;
}

int simap_stop(void)
{
    int ret = 0;

    if (simap_shutdown() != 0)
        ret = 5;
    return ret;
}

struct simap_h *simap_open(void *a, struct simap_cfg *cfg)
{
    struct simap_h *h;
    struct simap *p;

    h = simap_hAlloc();
    if (h == 0)
        return 0;
    p = simap_create();
    if (p == 0) {
        simap_hFree(h);
        return 0;
    }
    h->p = p;
    p->arg = cfg->arg;
    p->cb = cfg->cb;
    p->owner = h;
    return h;
}

int simap_hClose(struct simap_h *h)
{
    struct simap *p = h->p;

    if (h == 0)
        return -1;
    p->arg = 0;
    p->cb = 0;
    p->owner = 0;
    simap_hFree(h);
    if (p->state != 1) {
        if (simap_close(p) == 5)
            return -1;
    } else
        simap_destroy(&p);
    return 0;
}

int simap_ioctl(struct simap_h *h, struct simap_req2 *req)
{
    int ret = -1;
    struct simap *p;

    if (h == 0)
        return -1;
    p = h->p;
    if (p == 0)
        return -1;
    switch (req->cmd) {
    case 0:
        p->f29a = 300;
        if (p->state != 6)
            ret = -2;
        else {
            ret = 0;
            if (simap_send(p->f130, p->ch, req->data, req->len) == 2)
                ret = req->len;
        }
        break;
    case 1:
        if (simap_connect(p, req->data) != 5)
            ret = 0;
        break;
    case 2:
        if (simap_close(p) != 5)
            ret = 0;
        break;
    case 3:
        if (simap_credit(p) != 5)
            ret = 0;
        break;
    }
    return ret;
}

struct simap_h *simap_evOpen(void *a, struct simap_evCfg *cfg)
{
    struct simap_h *h;
    void *r;

    h = simap_hAlloc();
    if (h == 0)
        return 0;
    r = simap_evCbSet(cfg->cb);
    if (r == 0) {
        simap_hFree(h);
        return 0;
    }
    h->p = r;
    return h;
}

int simap_evClose(struct simap_h *h)
{
    if (h == 0)
        return -1;
    simap_evCbClear(h);
    simap_hFree(h);
    return 0;
}
