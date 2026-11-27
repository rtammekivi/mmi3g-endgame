/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int GRemoteCtrl_GetF8c(struct GRemoteCtrl *grc) __asm__("FUN_0810784a");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int AT_FormatCPBID(struct GRemoteCtrl_Elem *e, char *out) __asm__("FUN_08119cfc");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");

#define STR_CRLF ((const char *)0x083074b0)

void ATResp_CPBIDChanged(struct GRemoteCtrl *grc, struct GRemoteCtrl_Elem *e) __asm__("FUN_08119f04");

void ATResp_CPBIDChanged(struct GRemoteCtrl *grc, struct GRemoteCtrl_Elem *e)
{
    char buf[72];
    int len;

    if (grc->data.f308 == 3 && grc->data.f310 == 2 && GRemoteCtrl_GetF8c(grc) != 0) {
        len = 2;
        StarRec_PAL_strcpy(buf, STR_CRLF);
        if (grc->cfg.f80 != 0)
            len = AT_FormatCPBID(e, buf + 2) + 2;
        if (len > 2)
            GRemoteCtrl_ATSend(grc, buf, len);
    }
}
