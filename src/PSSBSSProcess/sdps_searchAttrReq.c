/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "sdp.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

int sdp_reqValid(unsigned char type, void *p, unsigned short len, void *attrs, unsigned char nattr, unsigned char cont) __asm__("FUN_081fa680");
int sdp_deLen(unsigned char *p, unsigned short *hl) __asm__("FUN_081fa344");
int bt_sdpCheckLen(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned char *p, unsigned int len, unsigned int min) __asm__("FUN_081f8e2c");
unsigned short bt_sdpSearch(struct bt_sdpSrv *s, unsigned char *p) __asm__("FUN_081f8fd8");
struct bt_sdpRec *bt_sdpRecByMask(unsigned short m) __asm__("FUN_081f8cf8");
int sdp_attrList(struct bt_sdpSrv *s, struct bt_sdpRec *r, unsigned char *p) __asm__("FUN_081f93ec");
unsigned short be16_get(const unsigned char *p) __asm__("FUN_081ea024");
void be16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
unsigned short bt_l2chMtu(unsigned short cid) __asm__("FUN_082279c0");
unsigned char bt_sdpNextSeq(void) __asm__("FUN_081f8ca4");
unsigned short sdps_attrCopy(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned short off, unsigned short len) __asm__("FUN_081f9594");
void bt_sdpSendRsp(struct bt_sdpSrv *s, struct bt_sdpFrame *f, int n, int hdr) __asm__("FUN_081f8d2c");
void bt_sdpSendErr(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned short code) __asm__("FUN_081f8db8");

void sdps_searchAttrReq(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned char *p, unsigned int len) __asm__("FUN_081f9880");

void sdps_searchAttrReq(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned char *p, unsigned int len)
{
    unsigned short hl;
    unsigned short off;
    int n;
    int m;
    unsigned char *e;
    unsigned char cont;
    unsigned short num;
    unsigned int hdr;
    struct dl *q;
    int t;

    if (!sdp_reqValid(p[0], p + 5, len - 5, 0, 0, 0xff)) {
        bt_sdpSendErr(s, f, 3);
        return;
    }
    n = sdp_deLen(p + 5, &hl) + hl;
    m = sdp_deLen(p + n + 7, &off) + off + n;
    e = p + m;
    cont = e[7];
    if (!bt_sdpCheckLen(s, f, p, len, m + cont + 3))
        return;
    f->f34 = 7;
    off = 0;
    if (cont == 0) {
        bt_sdpSearch(s, p + 5);
        s->conn->rlen = 3;
        for (q = (&bt_glob.sdp.recs)->next; q != &bt_glob.sdp.recs; q = q->next)
            if (((struct bt_sdpRec *)q)->mask & s->conn->mask)
                s->conn->rlen += sdp_attrList(s, (struct bt_sdpRec *)q, p + n + 7) + 3;
        f->data[2] = 0x36;
        be16_put(f->data + 3, s->conn->rlen - 3);
        off = 3;
        hdr = 3;
        s->conn->cont = 0;
        s->conn->st = 6;
    } else if (cont != 1 || e[8] != s->conn->cont) {
        bt_sdpSendErr(s, f, 5);
        return;
    } else
        hdr = 0;
    num = MIN(bt_l2chMtu(s->conn->cid), 0x80);
    num -= 9;
    num = MIN(num, be16_get(p + n + 5));
    if (s->conn->rlen > num)
        s->conn->cont = bt_sdpNextSeq();
    else {
        num = s->conn->rlen;
        s->conn->cont = 0;
    }
    be16_put(f->data, num);
    num += 2;
    off += 2;
    s->conn->rlen -= hdr;
    while (off < num) {
        if (s->conn->st <= 5) {
            t = num - off;
            if (t > s->conn->len)
                t = s->conn->len;
            hl = t;
            off = sdps_attrCopy(s, f, off, off + t);
            s->conn->len -= hl;
            s->conn->rlen -= hl;
            if (s->conn->len == 0)
                s->conn->st = 6;
        } else {
            s->conn->rec = bt_sdpRecByMask(s->conn->mask);
            s->conn->len = sdp_attrList(s, s->conn->rec, p + n + 7) + 3;
            s->conn->len = MIN(s->conn->len, s->conn->rlen);
            s->conn->st = 0;
            s->conn->rec->mask &= ~s->conn->mask;
        }
    }
    bt_sdpSendRsp(s, f, off, 20);
}
