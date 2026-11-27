/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "crdser.h"

struct crdser_addr {
    unsigned char b[6];
};

struct crdser_addr crdser_str2addr(const char *s) __asm__("FUN_081e981c");
int crdser_lnkOpen(struct crdser *s, struct crdser_addr *addr, unsigned char *req, struct obex_dev **dev) __asm__("FUN_081f0514");
int crdser_connect(struct crdser *s, const char *addr) __asm__("FUN_08212524");

int crdser_connect(struct crdser *s, const char *addr)
{
    int ret = 0;
    int r;
    struct crdser_addr a;
    struct {
        unsigned char type;
        unsigned char f1;
        unsigned short f2;
    } req;
    struct btport_ev ev;

    if (s == 0)
        return 3;
    if (addr == 0)
        return 3;
    if (s->fa0 != 0)
        ret = 5;
    else {
        s->fa0 = 2;
        s->sniff.attempt = crdser_cfg.sniff.attempt;
        s->sniff.timeout = crdser_cfg.sniff.timeout;
        s->sniff.intv.min = crdser_cfg.sniff.intv.min;
        s->sniff.intv.max = crdser_cfg.sniff.intv.max;
        s->sniff.mode = crdser_cfg.sniff.mode;
        a = crdser_str2addr(addr);
        req.type = 1;
        req.f1 = 0;
        req.f2 = 0;
        r = crdser_lnkOpen(s, &a, (unsigned char *)&req, &s->dev);
        switch (r) {
        case 0:
            ev.code = 7;
            ev.reason = 0;
            ev.port = (struct btport *)s;
            crdser_event(&ev);
            break;
        case 2:
            break;
        default:
            s->fa0 = 0;
            ret = 5;
            break;
        }
    }
    return ret;
}
