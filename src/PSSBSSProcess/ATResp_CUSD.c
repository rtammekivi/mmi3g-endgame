/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATUssd {
    unsigned int status;
    char text[1];
};

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int AT_HexEncode(char *dst, const char *src) __asm__("FUN_081194bc");
extern const char str_cusd[] __asm__("s_08307b74");
extern const char str_open[] __asm__("d_08307b80");
extern const char str_error[] __asm__("s_083074c8");

#define STR_QUOTE ((const char *)0x08307b84)

int ATResp_CUSD(struct GRemoteCtrl *grc, const struct ATUssd *u, int err) __asm__("FUN_0811acbc");

int ATResp_CUSD(struct GRemoteCtrl *grc, const struct ATUssd *u, int err)
{
    char buf[388];
    int n;

    n = StarRec_PAL_sprintf(buf, str_cusd, u->status);
    if (u->text[0] != 0) {
        StarRec_PAL_strcpy(buf + n, str_open);
        n += 2;
        AT_HexEncode(buf + n, u->text);
        StarRec_PAL_strcat(buf, STR_QUOTE);
    }
    if (err != 0)
        StarRec_PAL_strcat(buf, str_error);
    return GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_strlen(buf));
}
