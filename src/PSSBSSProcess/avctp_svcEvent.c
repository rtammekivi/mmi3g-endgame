/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avctp.h"

struct avctp_svcEv {
    unsigned char type;
    unsigned char f1[7];
    unsigned char *svc;
};

int avct_connect(struct avct_chan *c, void *a) __asm__("FUN_0821b1b0");
int avctp_sdpResult(unsigned char *svc, struct avctp *c) __asm__("FUN_08222974");
int avctp_open(struct avctp *c, unsigned char a) __asm__("FUN_082228b4");
void avctp_closed(struct avctp *c, void *arg) __asm__("FUN_0821f8a0");

void avctp_svcEvent(struct avctp_svcEv *e) __asm__("FUN_08222a6c");

void avctp_svcEvent(struct avctp_svcEv *e)
{
    struct avctp *c = (struct avctp *)(e->svc - 0x19c);
    void *dev;
    int r;

    if (c->link.acl == 0) {
        if (dl_contains(&obex_links, &c->link.dl) != 0)
            avctp_closed(c, (void *)c->link.f14);
        return;
    }
    dev = c->link.acl->dev;

    switch (e->type) {
    case 0x32:
        r = avctp_sdpResult(e->svc, c);
        if (r == 0) {
            avct_connect(&c->ch, dev);
            return;
        }
        if (r == 24 && avctp_open(c, 1) == 2)
            return;
    case 0x33:
    case 0x34:
        if (avct_connect(&c->ch, dev) != 2)
            avctp_closed(c, dev);
        break;
    }
}
