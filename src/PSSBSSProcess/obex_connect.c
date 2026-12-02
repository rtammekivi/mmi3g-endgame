/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "obexreg.h"

struct obex_connCfg {
    char mode;
    char pad1[3];
    unsigned char peer[0x18];
};

int obex_defaultMode(void) __asm__("FUN_081e5c68");
int obex_clientConnect(void *peer, struct obex_creg *c, struct obex_lower **l) __asm__("FUN_081e6cc0");
int obex_attach(struct obex *o, struct obex_lower *l) __asm__("FUN_081e62bc");

int obex_connect(struct obex_creg *c, struct obex *o, struct obex_connCfg *cfg) __asm__("FUN_081e62d8");

int obex_connect(struct obex_creg *c, struct obex *o, struct obex_connCfg *cfg)
{
    int ret = 11;
    struct obex_lower *l = 0;
    unsigned char mode;
    int m;

    obex_lock();
    if (c == 0 || o == 0 || cfg == 0)
        ret = 18;
    else {
        m = cfg->mode;
        mode = m;
        if (mode == 0)
            ret = 18;
        else if (mode != (unsigned char)(obex_defaultMode() & m)) {
            __asm__ volatile ("" : : "r" (o), "r" (m), "r" (mode), "r" (mode));
            ret = 18;
        } else if (o->ch.lower == 0) {
            ret = 18;
            if (mode == 4)
                ret = obex_clientConnect(cfg->peer, c, &l);
        }
    }
    __asm__ volatile ("" : : "r" (cfg));
    if (ret == 0 || ret == 2) {
        obex_attach(o, l);
        o->f16 = cfg->mode;
        l->mode = cfg->mode;
    }
    if (ret == 0)
        o->f17 = 1;
    obex_unlock();
    return ret;
}
