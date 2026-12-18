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
    int f = CONNS;

    for (i = 0; i < CONNS; i++) {
        if (tab[i].c == c)
            return tab[i].buf[rsp];
        if (f == CONNS && (tab[i].c == 0 || dl_contains(&avct.chans, &tab[i].c->ch.link) == 0))
            f = i;
    }
    if (f == CONNS)
        return 0;
    tab[f].c = c;
    return tab[f].buf[rsp];
}
