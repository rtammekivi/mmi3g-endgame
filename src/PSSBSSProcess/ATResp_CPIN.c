/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATMap;
const char *AT_MapLookup(const struct ATMap *m, int key) __asm__("FUN_08119898");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
void ATResp_CTELCheck(struct GRemoteCtrl *grc) __asm__("FUN_0811b044");
extern const char str_cpin[] __asm__("s_08307c54");

#define CPIN_STATES ((const struct ATMap *)0x08307e58)

int ATResp_CPIN(struct GRemoteCtrl *grc) __asm__("FUN_0811b078");

int ATResp_CPIN(struct GRemoteCtrl *grc)
{
    char buf[40];
    int st = grc->data.f310;
    const char *s;

    if (st == 10 && grc->data.f308 == 3) {
        grc->data.f308 = st;
        ATResp_CTELCheck(grc);
    }
    if (st == 0xff)
        st = 0;
    if (st != 2) {
        grc->data.smsNew.index = 0;
        grc->data.f8e98 = 1;
    }
    s = AT_MapLookup(CPIN_STATES, st);
    if (s != 0)
        GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_cpin, s));
    return 1;
}
