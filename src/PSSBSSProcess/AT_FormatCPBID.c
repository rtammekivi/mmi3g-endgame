/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int AT_HexEncode(char *dst, const char *src) __asm__("FUN_081194bc");
const char *GRemoteCtrl_Name(int i) __asm__("FUN_08107594");
extern const char str_hex8[] __asm__("s_08307720");
extern const char str_cpbid[] __asm__("s_08307728");

int AT_FormatCPBID(struct GRemoteCtrl_Elem *e, char *out) __asm__("FUN_08119cfc");

int AT_FormatCPBID(struct GRemoteCtrl_Elem *e, char *out)
{
    char hex[12];
    char id[52];
    int editable;

    if (e->ident == 0)
        return 0;
    editable = 0;
    StarRec_PAL_sprintf(hex, str_hex8, e->ident);
    AT_HexEncode(id, hex);
    if (e->editable == 1)
        editable = 1;
    return StarRec_PAL_sprintf(out, str_cpbid, GRemoteCtrl_Name(e->id), id, editable);
}
