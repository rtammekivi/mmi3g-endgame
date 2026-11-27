/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "crdser.h"

int crdser_isOpen(struct crdser *s) __asm__("FUN_08211e98");

int crdser_isOpen(struct crdser *s)
{
    if (s == 0)
        return 3;
    return btport_isOpen(s->port);
}

int crdser_ctlOn(struct crdser *s) __asm__("FUN_08211ec0");

int crdser_ctlOn(struct crdser *s)
{
    if (s == 0)
        return 3;
    s->sniff.attempt = crdser_cfg.sniff.attempt;
    s->sniff.timeout = crdser_cfg.sniff.timeout;
    s->sniff.intv.min = crdser_cfg.sniff.intv.min;
    s->sniff.intv.max = crdser_cfg.sniff.intv.max;
    s->sniff.mode = crdser_cfg.sniff.mode;
    return btport_ctlOn(s->port);
}

int crdser_ctlOff(struct crdser *s) __asm__("FUN_08211f1c");

int crdser_ctlOff(struct crdser *s)
{
    if (s == 0)
        return 3;
    return btport_ctlOff(s->port);
}

int crdser_disconnect(struct crdser *s) __asm__("FUN_08211f44");

int crdser_disconnect(struct crdser *s)
{
    if (s == 0)
        return 3;
    return btport_disconnect(s->port);
}

int crdser_send(struct crdser *s, void *buf, unsigned short len) __asm__("FUN_08211f6c");

int crdser_send(struct crdser *s, void *buf, unsigned short len)
{
    if (s == 0)
        return 3;
    return btport_send(s->port, buf, len);
}

int crdser_flowOn(struct crdser *s) __asm__("FUN_08211f94");

int crdser_flowOn(struct crdser *s)
{
    if (s == 0)
        return 3;
    return btport_flowOn(s->port);
}
