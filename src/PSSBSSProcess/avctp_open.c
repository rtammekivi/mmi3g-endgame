/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avctp.h"

extern const unsigned char avctp_sdpUuid[24] __asm__("d_08390c54");

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_putBE16(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
int btp_svcSearch(struct avctp_search *s, unsigned char a) __asm__("FUN_081f86f8");
void avctp_svcEvent(void *e) __asm__("FUN_08222a6c");

int avctp_open(struct avctp *c, unsigned char a) __asm__("FUN_082228b4");

int avctp_open(struct avctp *c, unsigned char a)
{
    unsigned short uuid;

    if (a == 0) {
        bt_memcpy(c->sdpUuid, avctp_sdpUuid, sizeof(c->sdpUuid));
        if (c->f0 == 0x110e)
            uuid = 0x110c;
        else if (c->f0 == 0x110c)
            uuid = 0x110e;
        else
            return 1;
        bt_putBE16(&c->sdpUuid[3], uuid);
        c->svc.uuid = c->sdpUuid;
        c->svc.f14 = 24;
        c->svc.fc = 6;
        c->svc.cb = avctp_svcEvent;
        c->svc.f2a = 1;
        c->svc.f2c = uuid;
        c->svc.f2e = 0;
    }
    c->svc.f8 = c->link.acl->dev;
    return btp_svcSearch(&c->svc, a);
}
