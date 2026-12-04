/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "sdp.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

int sdp_reqValid(unsigned char type, void *p, unsigned short len, void *attrs, unsigned char nattr, unsigned char cont) __asm__("FUN_081fa680");
int sdp_deLen(unsigned char *p, unsigned short *hl) __asm__("FUN_081fa344");
int bt_sdpCheckLen(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned char *p, unsigned int len, unsigned int min) __asm__("FUN_081f8e2c");
unsigned int be32_get(const unsigned char *p) __asm__("FUN_081ea03e");
struct bt_sdpRec *bt_sdpRecByHandle(unsigned int h) __asm__("FUN_081f8ccc");
int sdp_attrList(struct bt_sdpSrv *s, struct bt_sdpRec *r, unsigned char *p) __asm__("FUN_081f93ec");
unsigned short be16_get(const unsigned char *p) __asm__("FUN_081ea024");
void be16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
unsigned short bt_l2chMtu(unsigned short cid) __asm__("FUN_082279c0");
unsigned char bt_sdpNextSeq(void) __asm__("FUN_081f8ca4");
unsigned short sdps_attrCopy(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned short off, unsigned short len) __asm__("FUN_081f9594");
void bt_sdpSendRsp(struct bt_sdpSrv *s, struct bt_sdpFrame *f, int n, int hdr) __asm__("FUN_081f8d2c");
void bt_sdpSendErr(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned short code) __asm__("FUN_081f8db8");

void sdps_attrReq(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned char *p, unsigned int len) __asm__("FUN_081f9b94");

void sdps_attrReq(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned char *p, unsigned int len)
{
    unsigned short hl;
    int n;
    unsigned char *e;
    unsigned char cont;
    unsigned short num;

    if (!sdp_reqValid(p[0], p + 5, len - 5, 0, 0, 0xff)) {
        bt_sdpSendErr(s, f, 3);
        return;
    }
    n = sdp_deLen(p + 11, &hl) + hl;
    e = p + n;
    cont = e[11];
    if (!bt_sdpCheckLen(s, f, p, len, n + cont + 7))
        return;
    s->conn->rec = bt_sdpRecByHandle(be32_get(p + 5));
    if (s->conn->rec == 0) {
        bt_sdpSendErr(s, f, 2);
        return;
    }
    f->f34 = 5;
    if (cont == 0) {
        s->conn->len = sdp_attrList(s, s->conn->rec, p + 11) + 3;
        s->conn->st = cont;
        s->conn->cont = cont;
    } else if (cont != 1 || e[12] != s->conn->cont) {
        bt_sdpSendErr(s, f, 5);
        return;
    }
    num = MIN(bt_l2chMtu(s->conn->cid), 0x80);
    num -= 9;
    num = MIN(num, be16_get(p + 9));
    if (s->conn->len > num)
        s->conn->cont = bt_sdpNextSeq();
    else {
        num = s->conn->len;
        s->conn->cont = 0;
    }
    be16_put(f->data, num);
    hl = 2;
    hl = sdps_attrCopy(s, f, hl, num + 2);
    s->conn->len -= num;
    bt_sdpSendRsp(s, f, hl, 20);
}
