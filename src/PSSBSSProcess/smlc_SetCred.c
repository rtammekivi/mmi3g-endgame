/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

extern const char smlc_authMd5[] __asm__("s_082e3a88");
extern const char smlc_authMac[] __asm__("s_082e3a98");

unsigned char bt_os_strcmp(const char *a, const char *b) __asm__("FUN_081d5c94");
void bt_memcpy(void *d, const void *s, unsigned short n) __asm__("FUN_081d5c38");
int sml_SetCredData(struct smlc_cred *c, char *data, unsigned short len) __asm__("FUN_080d84d8");

int smlc_SetCred(struct smlc_cred *c) __asm__("FUN_080c43c4");

int smlc_SetCred(struct smlc_cred *c)
{
    int ret;
    int notify = 0;

    if (c == 0 || c->type == 0 || c->data == 0)
        return 18;
    if (smlc.cred != 0)
        ret = 19;
    else if (smlc.state > 3 && (!(smlc.mode & 4) || !(smlc.flags & 8)))
        ret = 1;
    else {
        if (bt_os_strcmp(c->type, smlc_authMd5) == 0 || bt_os_strcmp(c->type, smlc_authMac) == 0) {
            if (c->out == 0 || c->outlen == 0 || c->outlen > 16) {
                ret = 18;
                goto out;
            }
            bt_memcpy(smlc.nonce, c->out, c->outlen);
            smlc.noncelen = c->outlen;
        }
        ret = sml_SetCredData(c, c->out, c->outlen);
        if (ret == 0) {
            smlc.cred = c;
            if (smlc.flags & 8) {
                smlc.state = 3;
                notify = 1;
            }
            smlc.mode &= ~0x10;
            smlc.flags &= ~8;
            if (bt_os_strcmp(c->type, smlc_authMac) == 0)
                smlc.mode |= 0x11;
            else
                smlc.mode |= 1;
            if (notify)
                smlc_Notify(14, 200);
        }
    }
out:
    return ret;
}
