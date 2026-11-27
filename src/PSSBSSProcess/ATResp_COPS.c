/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int GRemoteCtrl_GetF9c(struct GRemoteCtrl *grc) __asm__("FUN_08107690");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int AT_HexEncode(char *dst, const char *src) __asm__("FUN_081194bc");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_undefined[] __asm__("s_083074f4");
extern const char str_empty[] __asm__("d_083073a8");
extern const char str_cops[] __asm__("s_08307500");

void ATResp_COPS(struct GRemoteCtrl *grc) __asm__("FUN_08119604");

void ATResp_COPS(struct GRemoteCtrl *grc)
{
    char buf[80];
    char hex[56];
    const char *name;

    if (GRemoteCtrl_GetF9c(grc) != 0) {
        switch (grc->data.f308) {
        case 3:
        case 7:
        case 10:
            name = grc->data.oper.name;
            if (StarRec_PAL_strcmp(str_undefined, name) == 0)
                name = str_empty;
            AT_HexEncode(hex, name);
            GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_cops, grc->data.selectMode, hex));
            break;
        }
    }
}
