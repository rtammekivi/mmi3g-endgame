/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int AT_HexEncode(char *dst, const char *src) __asm__("FUN_081194bc");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_cimi[] __asm__("s_08307d08");
extern const char d_083074ef[] __asm__("d_083074ef");

void ATResp_CIMI(struct GRemoteCtrl *grc) __asm__("FUN_0811b4b8");

void ATResp_CIMI(struct GRemoteCtrl *grc)
{
    char buf[60];
    char simId[40];
    int len;

    StarRec_PAL_strncpy(simId, grc->data.simId, 40);
    if (simId[0] != 0) {
        len = StarRec_PAL_sprintf(buf, str_cimi);
        len += AT_HexEncode(buf + len, simId);
        GRemoteCtrl_ATSend(grc, buf, len + StarRec_PAL_sprintf(buf + len, d_083074ef + 1));
    }
}
