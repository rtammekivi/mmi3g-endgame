/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avctp.h"

enum { CONNS = 4 };

static struct {
    struct avctp *c;
    unsigned char buf[2][AVCTP_TXBUF];
} tab[CONNS];

unsigned char *avctp_txBuf(struct avctp *c, int rsp)
{
    int i;

    for (i = 0; i < CONNS && tab[i].c != c && tab[i].c != 0; i++)
        ;
    if (i == CONNS)
        return 0;
    tab[i].c = c;
    return tab[i].buf[rsp];
}
