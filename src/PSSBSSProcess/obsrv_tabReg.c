/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"
#include "obapp.h"

struct obsrv_attr {
    unsigned char b[12];
};

struct obsrv_tent {
    int used;
    struct obsrv_sdpRec rec;
    unsigned char f18[0x10];
    struct obsrv_attr attrs[6];
};

extern struct {
    int init;
    struct obsrv_tent e[1];
} obsrv_tab __asm__("d_083d373c");

extern const struct obsrv_attr obsrv_attrTmpl[6] __asm__("d_08390ce4");

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int obex_serverDesc(void *s, void *d, unsigned char want) __asm__("FUN_081e666c");
int obapp_slotAlloc(int a, int b) __asm__("FUN_08223e10");
int obapp_srvAdd(struct obapp_h *h, void *cfg) __asm__("FUN_08223208");
int obapp_srvRemove(struct obapp_h *h) __asm__("FUN_0822346c");
void obapp_hEvent(unsigned char *ev) __asm__("FUN_082259ac");
int obsrv_tabRegister(struct obapp_h *h) __asm__("FUN_08225714");
int obsrv_tabUnregister(struct obapp_h *h) __asm__("FUN_0822580c");
int obapp_srvRegister(struct obapp_h *h, void *cfg) __asm__("FUN_08225888");
int obapp_srvUnregister(struct obapp_h *h) __asm__("FUN_08225950");

int obsrv_tabRegister(struct obapp_h *h)
{
    int ret = 18;

    obex_lock();
    if (h != 0) {
        if (obsrv_tab.e[h->slot].used != 0)
            ret = 0;
        else {
            bt_memcpy(obsrv_tab.e[h->slot].attrs, obsrv_attrTmpl, sizeof obsrv_attrTmpl);
            obex_serverDesc(obapp_pool1.e[h->slot].sreg, &obsrv_tab.e[h->slot].attrs[1], 1);
            obsrv_tab.e[h->slot].rec.attrs = obsrv_tab.e[h->slot].attrs;
            obsrv_tab.e[h->slot].rec.nattr = 6;
            obsrv_tab.e[h->slot].rec.f10 = 0x100000;
            ret = sppch_sdpAdd(&obsrv_tab.e[h->slot].rec);
            if (ret == 0)
                obsrv_tab.e[h->slot].used = 1;
        }
    }
    obex_unlock();
    return ret;
}

int obsrv_tabUnregister(struct obapp_h *h)
{
    int ret = 1;

    obex_lock();
    if (__builtin_expect(h == 0, 0))
        ret = 18;
    else if (obsrv_tab.e[h->slot].used != 0) {
        ret = sppch_sdpRemove(&obsrv_tab.e[h->slot].rec);
        if (ret == 0)
            obsrv_tab.e[h->slot].used = 0;
    }
    obex_unlock();
    return ret;
}

int obapp_srvRegister(struct obapp_h *h, void *cfg)
{
    int ret = 18;

    obex_lock();
    if (h == 0 || cfg == 0)
        goto out;
    if (obsrv_tab.init != 1) {
        ret = 1;
        goto out;
    }
    h->nitem = 0;
    h->idx = 0;
    h->cb = obapp_hEvent;
    if (h->f14 == 2)
        h->slot = 0;
    else {
        int s = obapp_slotAlloc(1, 0);

        if (s != 0xff) {
            h->f14 = 1;
            h->slot = s;
        } else {
            h->f14 = 2;
            h->slot = 0;
        }
    }
    ret = obapp_srvAdd(h, cfg);
    if (ret == 0 && (ret = obsrv_tabRegister(h)) != 0)
        obapp_srvRemove(h);
out:
    obex_unlock();
    return ret;
}

int obapp_srvUnregister(struct obapp_h *h)
{
    int ret = 18;

    obex_lock();
    if (h != 0) {
        ret = 0;
        if (obsrv_tab.init == 1) {
            ret = obapp_srvRemove(h);
            if (ret == 0)
                obsrv_tabUnregister(h);
        }
    }
    obex_unlock();
    return ret;
}
