/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btser.h"

struct btser_addr {
    unsigned char b[6];
};

struct btser_addr btser_str2addr(const char *s) __asm__("FUN_081e981c");
int btser_lnkOpen(struct btser *s, struct btser_addr *addr, unsigned char *req, struct obex_dev **dev) __asm__("FUN_081f0514");
int btser_connect(struct btser *s, const char *addr) __asm__("FUN_0820c530");

int btser_connect(struct btser *s, const char *addr)
{
    int ret = 0;
    int r;
    struct btser_addr a;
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
        s->sniff.attempt = btser_cfg.sniff.attempt;
        s->sniff.timeout = btser_cfg.sniff.timeout;
        s->sniff.intv.min = btser_cfg.sniff.intv.min;
        s->sniff.intv.max = btser_cfg.sniff.intv.max;
        s->sniff.mode = btser_cfg.sniff.mode;
        a = btser_str2addr(addr);
        req.type = 1;
        req.f1 = 0;
        req.f2 = 0;
        r = btser_lnkOpen(s, &a, (unsigned char *)&req, &s->dev);
        switch (r) {
        case 0:
            ev.code = 7;
            ev.reason = 0;
            ev.port = (struct btport *)s;
            btser_event(&ev);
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
