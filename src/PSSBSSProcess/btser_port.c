/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btser.h"

int btser_isOpen(struct btser *s) __asm__("FUN_0820bec4");

int btser_isOpen(struct btser *s)
{
    if (s == 0)
        return 3;
    return btport_isOpen(s->port);
}

int btser_ctlOn(struct btser *s) __asm__("FUN_0820beec");

int btser_ctlOn(struct btser *s)
{
    if (s == 0)
        return 3;
    s->sniff.attempt = btser_cfg.sniff.attempt;
    s->sniff.timeout = btser_cfg.sniff.timeout;
    s->sniff.intv.min = btser_cfg.sniff.intv.min;
    s->sniff.intv.max = btser_cfg.sniff.intv.max;
    s->sniff.mode = btser_cfg.sniff.mode;
    return btport_ctlOn(s->port);
}

int btser_disconnect(struct btser *s) __asm__("FUN_0820bf48");

int btser_disconnect(struct btser *s)
{
    if (s == 0)
        return 3;
    return btport_disconnect(s->port);
}

int btser_send(struct btser *s, void *buf, unsigned short len) __asm__("FUN_0820bf70");

int btser_send(struct btser *s, void *buf, unsigned short len)
{
    if (s == 0)
        return 3;
    return btport_send(s->port, buf, len);
}

int btser_flowOn(struct btser *s) __asm__("FUN_0820bf98");

int btser_flowOn(struct btser *s)
{
    if (s == 0)
        return 3;
    return btport_flowOn(s->port);
}
