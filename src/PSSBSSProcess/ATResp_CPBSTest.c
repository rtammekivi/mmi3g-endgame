/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATMap;
const char *AT_MapLookup(const struct ATMap *m, int key) __asm__("FUN_08119898");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_cpbsHead[] __asm__("s_08307644");
extern const char str_quoted[] __asm__("s_083074a8");

#define AT_PB_STORAGES ((const struct ATMap *)0x08307df0)
#define STR_COMMA ((const char *)0x083074a4)
#define STR_CLOSE ((const char *)0x08307650)

int ATResp_CPBSTest(struct GRemoteCtrl *grc, const int *list, int n) __asm__("FUN_08119980");

int ATResp_CPBSTest(struct GRemoteCtrl *grc, const int *list, int n)
{
    char tmp[12];
    char buf[80];
    int i;
    const char *s;

    if (list == 0)
        n = 0;
    StarRec_PAL_sprintf(buf, str_cpbsHead);
    for (i = 0; i < n; i++) {
        s = AT_MapLookup(AT_PB_STORAGES, list[i]);
        if (s != 0) {
            if (i > 0)
                StarRec_PAL_strcat(buf, STR_COMMA);
            StarRec_PAL_sprintf(tmp, str_quoted, s);
            StarRec_PAL_strcat(buf, tmp);
        }
    }
    StarRec_PAL_strcat(buf, STR_CLOSE);
    return GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_strlen(buf));
}
