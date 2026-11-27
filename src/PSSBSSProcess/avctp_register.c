/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avctp.h"

extern const char avctp_off[] __asm__("d_0839054d+0x6c3");
extern const char avctp_eq[] __asm__("d_0839054d+0x6c7");
extern const char avctp_on[] __asm__("d_0839054d+0x6cb");
extern const char avctp_repeat[] __asm__("s_08390c1c");
extern const char avctp_all[] __asm__("d_08390c23+1");
extern const char avctp_group[] __asm__("s_08390c28");
extern const char avctp_single[] __asm__("s_08390c30");
extern const char avctp_shuffle[] __asm__("s_08390c38");
extern const char avctp_scan[] __asm__("s_08390c40");
extern const char avctp_empty[] __asm__("d_08390c45+3");

int avct_add(struct avct_chan *c, void *cb) __asm__("FUN_0821b0d4");
int avct_remove(struct avct_chan *c) __asm__("FUN_0821b154");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void avctp_chanEvent(void) __asm__("FUN_082218b4");
int avctp_alloc(struct avctp *c) __asm__("FUN_08222720");
void avctp_timeout(void *t) __asm__("FUN_0821fe58");

int avctp_register(struct avctp *c, void (*cb)(struct avctp *c, struct avctp_ev *e), unsigned short uuid) __asm__("FUN_0821f4bc");

int avctp_register(struct avctp *c, void (*cb)(struct avctp *c, struct avctp_ev *e), unsigned short uuid)
{
    int ret;
    unsigned char i;

    if (c == 0)
        return 18;
    if (cb == 0)
        return 18;
    ret = avct_add(&c->ch, avctp_chanEvent);
    if (ret == 0) {
    c->f0 = uuid;
    c->cb = cb;
    bt_memset(&c->link, 0, 0x88);
    ret = avctp_alloc(c);
    if (ret != 0)
        avct_remove(&c->ch);
    c->timer.fn = avctp_timeout;
    c->timer.c = c;
    c->rbase = c->rbuf;
    c->rsp.data = c->rbuf;
    c->rsize = 0x400;
    c->fa2c = 0;
    c->req.data = c->cbuf;
    c->f404 = 0;
    c->req.cont = 0;
    c->rsp.cont = 0;
    c->f608 = 0;
    c->attr[0].id = 1;
    c->pas[0].name = avctp_eq;
    c->pas[0].nlen = 2;
    c->attr[0].type = 1;
    c->pas[0].u.a2.v[0] = avctp_off;
    c->pas[0].u.a2.len[0] = 3;
    c->pas[0].u.a2.v[1] = avctp_on;
    c->pas[0].u.a2.len[1] = 2;
    c->attr[1].id = 2;
    c->pas[1].name = avctp_repeat;
    c->pas[1].nlen = 6;
    c->attr[1].type = 1;
    c->pas[1].u.a4.v[0] = avctp_off;
    c->pas[1].u.a4.len[0] = 3;
    c->pas[1].u.a4.v[1] = avctp_single;
    c->pas[1].u.a4.len[1] = 6;
    c->pas[1].u.a4.v[2] = avctp_all;
    c->pas[1].u.a4.len[2] = 3;
    c->pas[1].u.a4.v[3] = avctp_group;
    c->pas[1].u.a4.len[3] = 5;
    c->attr[2].id = 3;
    c->pas[2].name = avctp_shuffle;
    c->pas[2].nlen = 7;
    c->attr[2].type = 1;
    c->pas[2].u.a3.v[0] = avctp_off;
    c->pas[2].u.a3.len[0] = 3;
    c->pas[2].u.a3.v[1] = avctp_all;
    c->pas[2].u.a3.len[1] = 3;
    c->pas[2].u.a3.v[2] = avctp_group;
    c->pas[2].u.a3.len[2] = 5;
    c->attr[3].id = 4;
    c->pas[3].name = avctp_scan;
    c->pas[3].nlen = 4;
    c->attr[3].type = 1;
    c->pas[3].u.a3.v[0] = avctp_off;
    c->pas[3].u.a3.len[0] = 3;
    c->pas[3].u.a3.v[1] = avctp_all;
    c->pas[3].u.a3.len[1] = 3;
    c->pas[3].u.a3.v[2] = avctp_group;
    c->pas[3].u.a3.len[2] = 5;
    c->elem[0].id = 1;
    c->elem[0].text = avctp_empty;
    c->elem[0].len = 0;
    c->elem[1].id = 2;
    c->elem[1].text = avctp_empty;
    c->elem[1].len = 0;
    c->elem[2].id = 3;
    c->elem[2].text = avctp_empty;
    c->elem[2].len = 0;
    c->elem[3].id = 4;
    c->elem[3].text = avctp_empty;
    c->elem[3].len = 0;
    c->elem[4].id = 5;
    c->elem[4].text = avctp_empty;
    c->elem[4].len = 0;
    c->elem[5].id = 6;
    c->elem[5].text = avctp_empty;
    c->elem[5].len = 0;
    c->elem[6].id = 7;
    c->elem[6].text = avctp_empty;
    c->elem[6].len = 0;
    c->f364 = 0;
    c->f36c = -1;
    c->nattr = 3;
    c->f28e = 1;
    c->f28d = 0;
    c->f368 = 0;
    c->f35c = 0;
    c->f360 = 0;
    c->f369 = 0;
    c->f38c = 0;
    c->f390 = 0;
    c->f388 = 0;
    for (i = 0; i < 16; i++)
        c->used[i] = 0;
    c->f370 = 1;
    c->f372 = 106;
    c->f386 = 106;
    c->busy = 0;
    c->cbusy = 0;
    }
    return ret;
}
