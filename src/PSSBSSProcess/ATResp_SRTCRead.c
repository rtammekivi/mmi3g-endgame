/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_srtc[] __asm__("s_08307844");
extern const char str_srtcLong[] __asm__("s_08307864");

int ATResp_SRTCRead(struct GRemoteCtrl *grc) __asm__("FUN_0811a294");

int ATResp_SRTCRead(struct GRemoteCtrl *grc)
{
    char buf[40];
    int len;
    unsigned int on = 1;

    if (grc->cfg.fcc < 200)
        len = StarRec_PAL_sprintf(buf, str_srtc, on, 5, on, 5, on);
    else
        len = StarRec_PAL_sprintf(buf, str_srtcLong, on, 5, on, 5, on);
    return GRemoteCtrl_ATSend(grc, buf, len);
}
