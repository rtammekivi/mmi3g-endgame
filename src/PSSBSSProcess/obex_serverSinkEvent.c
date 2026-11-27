/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "obexreg.h"

struct obex_sinkev {
    unsigned char code;
    char pad1[3];
    char *sink;
};

void obex_serverSinkEvent(const struct obex_sinkev *ev) __asm__("FUN_081e67e8");

void obex_serverSinkEvent(const struct obex_sinkev *ev)
{
    struct obex_sreg *s;

    obex_lock();
    s = (struct obex_sreg *)(ev->sink - 0x9c);
    switch (ev->code) {
    case 101:
        obex_regPublish(&s->r.fac);
        break;
    case 100:
    case 103:
    case 104:
        s->r.state = 1;
        break;
    }
    obex_unlock();
}
