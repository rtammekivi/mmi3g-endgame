/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
struct GRemoteCtrl_Elem *GRemoteCtrl_Elem(struct GRemoteCtrl *grc, unsigned int i) __asm__("FUN_081075b0");
int AT_FormatCPBID(struct GRemoteCtrl_Elem *e, char *out) __asm__("FUN_08119cfc");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");

#define STR_CRLF ((const char *)0x083074b0)

int ATResp_CPBIDList(struct GRemoteCtrl *grc) __asm__("FUN_08119de4");

int ATResp_CPBIDList(struct GRemoteCtrl *grc)
{
    char buf[400];
    int i;
    int len = 2;

    StarRec_PAL_strcpy(buf, STR_CRLF);
    for (i = 0; i <= 12; i++) {
        switch (i) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 9:
        case 10:
        case 11:
            if (grc->cfg.f80 != 0)
                len += AT_FormatCPBID(GRemoteCtrl_Elem(grc, i), buf + len);
            break;
        }
    }
    if (len > 2) {
        GRemoteCtrl_ATSend(grc, buf, len);
        return 1;
    }
    return 0;
}
