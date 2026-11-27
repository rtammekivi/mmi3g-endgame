/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_cecn[] __asm__("s_08307498");
extern const char d_083074a2[] __asm__("d_083074a2");
extern const char str_cecnNumber[] __asm__("s_083074a8");
extern const char d_083074ad[] __asm__("d_083074ad");

void ATResp_CECN(struct GRemoteCtrl *grc, char (*nums)[41], int count) __asm__("FUN_081192c0");

void ATResp_CECN(struct GRemoteCtrl *grc, char (*nums)[41], int count)
{
    char buf[200];
    unsigned int len;
    int i;

    if (grc->cfg.f80 == 0)
        return;
    if (nums == 0 || count == 0)
        return;
    len = StarRec_PAL_sprintf(buf, str_cecn);
    for (i = 0; i < count; i++) {
        if (len > 140) {
            if (GRemoteCtrl_ATSend(grc, buf, len) != 0)
                break;
            len = 0;
        }
        if (i > 0)
            len += StarRec_PAL_sprintf(buf + len, d_083074a2 + 2);
        len += StarRec_PAL_sprintf(buf + len, str_cecnNumber, nums[i]);
    }
    GRemoteCtrl_ATSend(grc, buf, len + StarRec_PAL_sprintf(buf + len, d_083074ad + 3));
}
