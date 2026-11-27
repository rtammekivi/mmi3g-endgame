/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATSmsc {
    int type;
    char number[1];
};

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int AT_HexEncode(char *dst, const char *src) __asm__("FUN_081194bc");
extern const char str_csca[] __asm__("s_08307bdc");

void ATResp_CSCA(struct GRemoteCtrl *grc, const struct ATSmsc *sc) __asm__("FUN_0811ae88");

void ATResp_CSCA(struct GRemoteCtrl *grc, const struct ATSmsc *sc)
{
    char hex[164];
    char buf[192];

    if (grc->cfg.f80 != 0) {
        AT_HexEncode(hex, sc->number);
        StarRec_PAL_sprintf(buf, str_csca, hex, sc->type);
        GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_strlen(buf));
    }
}
