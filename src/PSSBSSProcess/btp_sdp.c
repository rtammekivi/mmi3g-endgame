/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpool.h"

extern const unsigned char btp_sdpAttrs0[84] __asm__("d_08390580");
extern const unsigned char btp_sdpAttrs1[84] __asm__("d_083904d0");
extern const unsigned char btp_uuid0[] __asm__("d_083904b8");
extern const unsigned char btp_uuid1[] __asm__("d_083904a0");

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int sppch_sdpAdd(struct btp_sdpRec *r) __asm__("FUN_081fa20c");
int sppch_sdpRemove(struct btp_sdpRec *r) __asm__("FUN_081fa124");
unsigned char btp_svcSearch(struct btp_svc *s, unsigned char a) __asm__("FUN_081f86f8");
void btp_svcEvent(struct btp_svcEv *e) __asm__("FUN_08214a58");

int btp_sdpAdd(unsigned char w) __asm__("FUN_082146fc");
int btp_sdpRemove(unsigned char w) __asm__("FUN_082147a4");
int btp_svcStart(struct btp_dev *d, unsigned char w, unsigned char a) __asm__("FUN_082147ec");

int btp_sdpAdd(unsigned char w)
{
    int ret = 1;

    if (w == 0) {
        bt_memcpy(btp_glob.sdp[0].attrs, btp_sdpAttrs0, 84);
        btp_glob.sdp[0].rec.attrs = btp_glob.sdp[0].attrs;
        btp_glob.sdp[0].rec.nattr = 7;
        btp_glob.sdp[0].rec.f10 = 0x80428;
        ret = sppch_sdpAdd(&btp_glob.sdp[0].rec);
        if (ret != 0)
            goto out;
    }
    if (w == 1) {
        bt_memcpy(btp_glob.sdp[1].attrs, btp_sdpAttrs1, 84);
        btp_glob.sdp[1].rec.attrs = btp_glob.sdp[1].attrs;
        btp_glob.sdp[1].rec.nattr = 7;
        btp_glob.sdp[1].rec.f10 = 0x40428;
        ret = sppch_sdpAdd(&btp_glob.sdp[1].rec);
    }
out:
    return ret;
}

int btp_sdpRemove(unsigned char w)
{
    int ret = 1;

    if (w == 0) {
        ret = sppch_sdpRemove(&btp_glob.sdp[0].rec);
        if (ret != 0)
            goto out;
    }
    if (w == 1)
        ret = sppch_sdpRemove(&btp_glob.sdp[1].rec);
out:
    return ret;
}

int btp_svcStart(struct btp_dev *d, unsigned char w, unsigned char a)
{
    struct btp_svc *s;
    const unsigned char *uuid;
    int ret = 1;

    if (w == 0) {
        s = &d->svc;
        uuid = btp_uuid0;
    } else if (w == 1) {
        s = &d->svc;
        uuid = btp_uuid1;
    } else
        goto out;
    s->uuid = uuid;
    d->svc.f14 = 24;
    d->svc.fc = 6;
    s->cb = btp_svcEvent;
    s->f8 = d->cfg->f20;
    ret = btp_svcSearch(s, a);
out:
    return ret;
}
