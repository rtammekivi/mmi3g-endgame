/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "obexreg.h"

struct obex_sinkev;

void obex_serverSinkEvent(const struct obex_sinkev *ev) __asm__("FUN_081e67e8");
void obex_serverEvent(void) __asm__("FUN_081e66b8");
int bt_chOpen(void *c, void *arg, unsigned char n) __asm__("FUN_081f389c");
extern const char obex_serverDescData[] __asm__("d_08386d0c");

int obex_serverRegister(struct obex_sreg *s) __asm__("FUN_081e651c");

int obex_serverRegister(struct obex_sreg *s)
{
    struct obex *o = (struct obex *)((char *)s - 0x158);
    int ret;

    bt_memset(s, 0, sizeof(*s));
    s->r.fa0 = 0;
    s->r.f9c = 0;
    s->r.fa4 = obex_serverSinkEvent;
    s->r.f98 = o;
    if ((ret = obex_sinkRegister(&s->r.f9c)) == 0) {
        s->r.f0c = obex_serverEvent;
        s->fb4 = 0;
        s->r.f10 = 0x29b;
        s->r.f12 = 0;
        if (bt_chOpen(s->r.f4, &s->fb4, 4) != 0)
            return 1;
        bt_memcpy(s->fb5, obex_serverDescData, 19);
        s->fb5[13] = s->fb4;
        s->r.f8c = s->r.f4;
        s->r.f90 = &s->r.state;
        s->r.f88 = obex_regDesc;
        s->r.f94 = 4;
        s->r.state = 1;
        if (obex_regReady() == 1) {
            ret = obex_regPublish(&s->r.fac);
            if (ret != 0)
                return ret;
        }
        ret = 0;
    }
    return ret;
}
