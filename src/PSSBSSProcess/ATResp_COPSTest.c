/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int AT_HexEncode(char *dst, const char *src) __asm__("FUN_081194bc");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_cops[] __asm__("s_08307824");

void ATResp_COPSTest(struct GRemoteCtrl *grc, struct GRemoteCtrl_Oper *ops) __asm__("FUN_0811a1ec");

void ATResp_COPSTest(struct GRemoteCtrl *grc, struct GRemoteCtrl_Oper *ops)
{
    char buf[104];
    char name[56];
    char shortName[20];
    char code[16];
    unsigned int i;

    for (i = 0; i < 25; i++) {
        if (ops[i].f0 != 0) {
            AT_HexEncode(name, ops[i].name);
            AT_HexEncode(shortName, ops[i].shortName);
            AT_HexEncode(code, ops[i].code);
            GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_cops, ops[i].f0 - 1, name, shortName, code));
        }
    }
}
