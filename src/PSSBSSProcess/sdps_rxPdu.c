/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-cse-skip-blocks */
#include "sdp.h"

unsigned short bt_getBE16(unsigned char *p) __asm__("FUN_081ea024");
void bt_putBE16(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
void bt_sdpSendErr(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned short code) __asm__("FUN_081f8db8");
void sdps_searchReq(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned char *p, unsigned int len) __asm__("FUN_081f908c");
void sdps_attrReq(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned char *p, unsigned int len) __asm__("FUN_081f9b94");
void sdps_searchAttrReq(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned char *p, unsigned int len) __asm__("FUN_081f9880");

void sdps_rxPdu(struct bt_sdpSrv *s, unsigned int len, unsigned char *p) __asm__("FUN_081f9d80");

void sdps_rxPdu(struct bt_sdpSrv *s, unsigned int len, unsigned char *p)
{
    struct bt_sdpFrame *f = (struct bt_sdpFrame *)s->conn;
    int hdr = 20;
    unsigned short tid;

    s->conn->busy = 1;
    tid = 0;
    if (len > 2)
        tid = bt_getBE16(p + 1);
    bt_putBE16((unsigned char *)f + hdr + 33, tid);
    if (len <= 12) {
        bt_sdpSendErr(s, f, 4);
        return;
    }
    switch (p[0]) {
    case 2:
        sdps_searchReq(s, f, p, len);
        break;
    case 4:
        sdps_attrReq(s, f, p, len);
        break;
    case 6:
        sdps_searchAttrReq(s, f, p, len);
        break;
    default:
        bt_sdpSendErr(s, f, 3);
    }
}
