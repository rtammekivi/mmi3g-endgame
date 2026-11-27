/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpc.h"

int btpc_ctlOn(struct btpc *p) __asm__("FUN_0820d6e0");
int btpc_ctlOff(struct btpc *p) __asm__("FUN_0820d710");
int btpc_disconnect(struct btpc *p) __asm__("FUN_0820d738");
int btpc_send(struct btpc *p, void *buf, unsigned short len) __asm__("FUN_0820d760");
int btpc_flowOn(struct btpc *p) __asm__("FUN_0820d788");
int btpc_linkConnect(struct btpc *p) __asm__("FUN_0820d7b0");

int btpc_ctlOn(struct btpc *p)
{
    int r;

    if (p == 0)
        return 3;
    r = btport_ctlOn(p->port);
    if (r == 0)
        p->state = 2;
    return r;
}

int btpc_ctlOff(struct btpc *p)
{
    if (p == 0)
        return 3;
    return btport_ctlOff(p->port);
}

int btpc_disconnect(struct btpc *p)
{
    if (p == 0)
        return 3;
    return btport_disconnect(p->port);
}

int btpc_send(struct btpc *p, void *buf, unsigned short len)
{
    if (p == 0)
        return 3;
    return btport_send(p->port, buf, len);
}

int btpc_flowOn(struct btpc *p)
{
    if (p == 0)
        return 3;
    return btport_flowOn(p->port);
}

int btpc_linkConnect(struct btpc *p)
{
    int ret = 0;
    int unused[4];

    if (p == 0)
        return 3;
    switch (obex_linkConnect(&p->link)) {
    case 2:
    case 19:
        break;
    case 12:
        ret = 5;
        break;
    default:
        ret = 5;
        break;
    }
    return ret;
}
