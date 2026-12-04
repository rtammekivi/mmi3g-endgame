/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "sdp.h"

struct sdps_l2ev {
    unsigned char code;
    char pad1[3];
    struct bt_sdpSrv *s;
    int f8;
    unsigned short len;
    char pade[2];
    unsigned char *data;
};

struct bt_sdpConn *bt_sdpConnAlloc(void) __asm__("FUN_081f9e50");
void bt_l2Respond(unsigned short cid, unsigned char r, int a) __asm__("FUN_08227d8c") __attribute__((nothrow));
struct bt_sdpSrv *bt_lnkByCid(unsigned short cid, unsigned char alt) __asm__("FUN_081fa2e4");
int bt_l2Disconnect(unsigned short cid) __asm__("FUN_08227f88");
void sdps_rxPdu(struct bt_sdpSrv *s, unsigned short len, unsigned char *p) __asm__("FUN_081f9d80");
void bt_sdpSendErr(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned short code) __asm__("FUN_081f8db8");

void sdps_l2Event(unsigned short cid, struct sdps_l2ev *ev) __asm__("FUN_081f9f14");

void sdps_l2Event(unsigned short cid, struct sdps_l2ev *ev)
{
    struct bt_sdpSrv *s = ev->s;
    unsigned char r;
    struct bt_sdpConn *c;

    switch (ev->code) {
    case 1:
        r = 4;
        if (bt_glob.sdp.nconn <= 6 && s->conn == 0) {
            r = 0;
            s->conn = bt_sdpConnAlloc();
            bt_glob.sdp.nconn++;
            s->conn->cid = cid;
        }
        bt_l2Respond(cid, r, 0);
        break;
    case 4:
        s = bt_lnkByCid(cid, 0);
        if (s == 0)
            break;
        bt_glob.sdp.nconn--;
        s->conn->used = 0;
        s->conn->busy = 0;
        s->conn = 0;
        break;
    case 5:
        if (s->conn->busy == 0 && bt_glob.sdpF068 == 0)
            sdps_rxPdu(s, ev->len, ev->data);
        else if (bt_glob.sdpF068 != 0 && (c = s->conn)->busy == 0) {
            c->busy = 1;
            bt_sdpSendErr(s, (struct bt_sdpFrame *)c, 6);
        } else
            bt_l2Disconnect(cid);
        break;
    case 6:
        s->conn->busy = 0;
        break;
    }
}
