/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sdp.h"

unsigned short bt_getBE16(unsigned char *p) __asm__("FUN_081ea024");
void bt_sdpSendErr(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned short code) __asm__("FUN_081f8db8");

int bt_sdpCheckLen(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned char *p, unsigned int len, unsigned int min) __asm__("FUN_081f8e2c");

int bt_sdpCheckLen(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned char *p, unsigned int len, unsigned int min)
{
    unsigned int n = len - 5;

    if (n >= min && bt_getBE16(p + 3) >= min && bt_getBE16(p + 3) >= n
        && bt_getBE16(p + 3) <= n && bt_getBE16(p + 3) <= min)
        return 1;
    bt_sdpSendErr(s, f, 4);
    return 0;
}
