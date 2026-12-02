/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "sdp.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

int sdp_reqValid(unsigned char type, void *p, unsigned short len, void *attrs, unsigned char nattr, unsigned char cont) __asm__("FUN_081fa680");
int sdp_deLen(unsigned char *p, unsigned short *hl) __asm__("FUN_081fa344");
int bt_sdpCheckLen(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned char *p, unsigned int len, unsigned int min) __asm__("FUN_081f8e2c");
unsigned short bt_sdpSearch(struct bt_sdpSrv *s, unsigned char *p) __asm__("FUN_081f8fd8");
unsigned short be16_get(const unsigned char *p) __asm__("FUN_081ea024");
void be16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
void be32_put(unsigned char *p, unsigned int v) __asm__("FUN_081ea0ec");
unsigned short bt_l2chMtu(unsigned short cid) __asm__("FUN_082279c0");
unsigned char bt_sdpNextSeq(void) __asm__("FUN_081f8ca4");
void bt_sdpSendRsp(struct bt_sdpSrv *s, struct bt_sdpFrame *f, int n, int hdr) __asm__("FUN_081f8d2c");
void bt_sdpSendErr(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned short code) __asm__("FUN_081f8db8");

void bt_sdpSearchReq(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned char *p, unsigned int len) __asm__("FUN_081f908c");

void bt_sdpSearchReq(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned char *p, unsigned int len)
{
    unsigned short hl;
    int n;
    unsigned char *e;
    unsigned char cont;
    unsigned short num;
    unsigned short cnt;
    struct dl *q;

    if (!sdp_reqValid(p[0], p + 5, len - 5, 0, 0, 0xff)) {
        bt_sdpSendErr(s, f, 3);
        return;
    }
    n = sdp_deLen(p + 5, &hl) + hl;
    e = p + n;
    cont = e[7];
    if (!bt_sdpCheckLen(s, f, p, len, n + cont + 3))
        return;
    f->f34 = 3;
    if (cont == 0) {
        s->conn->total = bt_sdpSearch(s, p + 5);
        s->conn->total = MIN(s->conn->total, be16_get(e + 5));
        s->conn->sent = 0;
        s->conn->cont = 0;
    } else if (cont != 1 || e[8] != s->conn->cont) {
        bt_sdpSendErr(s, f, 5);
        return;
    }
    be16_put(f->data, s->conn->total);
    num = 0;
    hl = 4;
    if (s->conn->total != 0) {
        num = MIN(bt_l2chMtu(s->conn->cid), 0x80);
        num -= 10;
        cnt = num / 4;
        if (cnt < s->conn->total - s->conn->sent) {
            {
                register int k __asm__("r1") = (num - 1) / 4;
                cnt = k;
            }
            s->conn->cont = bt_sdpNextSeq();
        } else {
            cnt = s->conn->total - s->conn->sent;
            s->conn->cont = 0;
        }
        num = cnt;
        s->conn->sent += cnt;
        for (q = (&bt_glob.sdp.recs)->next; q != &bt_glob.sdp.recs; q = q->next) {
            if ((((struct bt_sdpRec *)q)->mask & s->conn->mask) != 0 && cnt != 0) {
                be32_put(f->data + hl, ((struct bt_sdpRec *)q)->handle);
                hl += 4;
                cnt--;
                ((struct bt_sdpRec *)q)->mask &= ~s->conn->mask;
            }
            if (s->conn->cont == 0)
                ((struct bt_sdpRec *)q)->mask &= ~s->conn->mask;
        }
    }
    be16_put(f->data + 2, num);
    bt_sdpSendRsp(s, f, hl, 20);
}
