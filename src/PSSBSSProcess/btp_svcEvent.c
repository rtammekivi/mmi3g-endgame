/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpool.h"

extern const unsigned char btp_uuid0[] __asm__("d_083904b8");

int btp_svcFound(struct btp_dev *d, struct btp_svc *s) __asm__("FUN_08214850");
int btp_devOpen(void *sub, void *a) __asm__("FUN_0821c034");
int btp_svcStart(struct btp_dev *d, unsigned char w, unsigned char a) __asm__("FUN_082147ec");
void btp_svcDone(struct btp_dev *d) __asm__("FUN_08214c5c");
void btp_svcEvent(struct btp_svcEv *e) __asm__("FUN_08214a58");

void btp_svcEvent(struct btp_svcEv *e)
{
    struct btp_svc *s = e->svc;
    struct btp_dev *d = (struct btp_dev *)((char *)s - 0x27c);
    int ret;
    unsigned char w;

    switch (e->type) {
    case 50:
        ret = btp_svcFound(d, s);
        if (ret == 0) {
            if (btp_devOpen(d->sub, d->cfg->f20) == 2)
                return;
        } else if (ret == 24) {
            if (s->uuid == btp_uuid0)
                w = 0;
            else
                w = 1;
            if (btp_svcStart(d, w, 1) == 2)
                return;
        }
    case 51:
    case 52:
        btp_svcDone(d);
    }
}
