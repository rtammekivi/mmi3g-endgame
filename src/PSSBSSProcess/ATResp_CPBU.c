/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int GRemoteCtrl_GetFa4(struct GRemoteCtrl *grc) __asm__("FUN_08107874");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int AT_HexEncode(char *dst, const char *src) __asm__("FUN_081194bc");
const char *GRemoteCtrl_Name(int i) __asm__("FUN_08107594");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_hex8[] __asm__("s_08307720");
extern const char str_cpbu0[] __asm__("s_08307740");
extern const char str_cpbu1[] __asm__("s_08307788");
extern const char str_cpbu2[] __asm__("s_083077c0");
extern const char str_cpbu3[] __asm__("s_083077f4");

void ATResp_CPBU(struct GRemoteCtrl *grc, struct GRemoteCtrl_Elem *e) __asm__("FUN_08119f90");

void ATResp_CPBU(struct GRemoteCtrl *grc, struct GRemoteCtrl_Elem *e)
{
    char hex[12];
    char ident[20];
    char prev[20];
    char name0[404];
    char name1[404];
    char out[200];
    int len;

    if (GRemoteCtrl_GetFa4(grc) != 0) {
        len = 0;
        StarRec_PAL_sprintf(hex, str_hex8, e->ident);
        AT_HexEncode(ident, hex);
        switch (e->mode) {
        case 0:
            StarRec_PAL_sprintf(hex, str_hex8, e->pb.prevIdent);
            AT_HexEncode(prev, hex);
            AT_HexEncode(name0, e->pb.entry[0].name);
            AT_HexEncode(name1, e->pb.entry[1].name);
            len = StarRec_PAL_sprintf(out, str_cpbu0, GRemoteCtrl_Name(e->id), prev,
                                      e->pb.entry[0].index + 1, e->pb.entry[0].number, e->pb.entry[0].numType,
                                      name0, e->pb.entry[0].category, e->pb.entry[0].entryId, ident,
                                      e->pb.entry[1].index + 1, e->pb.entry[1].number, e->pb.entry[1].numType,
                                      name1, e->pb.entry[1].category, e->pb.entry[1].motherId);
            break;
        case 1:
            StarRec_PAL_sprintf(hex, str_hex8, e->pb.prevIdent);
            AT_HexEncode(prev, hex);
            AT_HexEncode(name0, e->pb.entry[0].name);
            len = StarRec_PAL_sprintf(out, str_cpbu1, GRemoteCtrl_Name(e->id), prev, ident,
                                      e->pb.entry[0].index + 1, e->pb.entry[0].number, e->pb.entry[0].numType,
                                      name0, e->pb.entry[0].category, e->pb.entry[0].entryId);
            break;
        case 2:
            StarRec_PAL_sprintf(hex, str_hex8, e->pb.prevIdent);
            AT_HexEncode(prev, hex);
            AT_HexEncode(name0, e->pb.entry[0].name);
            len = StarRec_PAL_sprintf(out, str_cpbu2, GRemoteCtrl_Name(e->id), prev,
                                      e->pb.entry[0].index + 1, e->pb.entry[0].number, e->pb.entry[0].numType,
                                      name0, e->pb.entry[0].category, e->pb.entry[0].entryId, ident);
            break;
        case 3:
            StarRec_PAL_sprintf(hex, str_hex8, e->pb.prevIdent);
            AT_HexEncode(prev, hex);
            len = StarRec_PAL_sprintf(out, str_cpbu3, GRemoteCtrl_Name(e->id), prev, ident);
            break;
        }
        GRemoteCtrl_ATSend(grc, out, len);
    }
    e->mode = 5;
}
