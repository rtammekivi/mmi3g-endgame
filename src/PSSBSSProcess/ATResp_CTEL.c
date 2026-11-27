/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATMap;
const char *AT_MapLookup(const struct ATMap *m, int key) __asm__("FUN_08119898");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const struct ATMap at_ctelStates[] __asm__("d_08307d88");
extern const char str_ctel[] __asm__("s_08307630");

void ATResp_CTEL(struct GRemoteCtrl *grc) __asm__("FUN_081198c0");

void ATResp_CTEL(struct GRemoteCtrl *grc)
{
    char buf[40];
    int v = grc->data.fd50;
    int state = grc->data.f308;
    const char *s = AT_MapLookup(at_ctelStates, state);

    if (s != 0) {
        if (state == 7 || state == 10)
            v = 0;
        if (grc->cfg.fd0 != 0)
            v = 5;
        GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_ctel, s, v, grc->data.f30c));
    }
}
