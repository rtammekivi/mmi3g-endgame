/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

extern const char smlc_authMd5[] __asm__("s_082e3a88");
extern const char smlc_authMac[] __asm__("s_082e3a98");

unsigned char bt_os_strcmp(const char *a, const char *b) __asm__("FUN_081d5c94");
int sml_EncodeCred(struct smlc_cred *c) __asm__("FUN_080d795c");

int smlc_SetAuthResp(struct smlc_cred *c) __asm__("FUN_080c44fc");

int smlc_SetAuthResp(struct smlc_cred *c)
{
    int ret;

    if (c == 0)
        return 18;
    if (smlc.rx != 0)
        return 19;
    if ((bt_os_strcmp(c->type, smlc_authMd5) == 0 || bt_os_strcmp(c->type, smlc_authMac) == 0)
        && (c->data == 0 || c->len == 0))
        return 18;
    ret = sml_EncodeCred(c);
    if (ret != 0)
        return ret;
    smlc.rx = c;
    if (smlc.state <= 3)
        smlc.mode |= 2;
    else
        smlc.mode |= 0x80;
    return 0;
}
