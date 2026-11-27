/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

struct smlc_chal {
    char *type;
    char pad04[0x0c - 0x04];
    char *buf;
    char *out;
    unsigned short outlen;
    char *nonce;
    unsigned short noncelen;
};

extern const char smlc_authMac[] __asm__("s_082e3a98");

unsigned char bt_os_strcmp(const char *a, const char *b) __asm__("FUN_081d5c94");
int bt_os_memeq(const void *a, unsigned short alen, const void *b, unsigned short blen) __asm__("FUN_081d5c4c");
int sml_SetCredData(struct smlc_chal *c, char *data, unsigned short len) __asm__("FUN_080d84d8");
void internStarRec_PAL_free(void *p);

int smlc_CheckChallenge(struct smlc_chal *c) __asm__("FUN_080c459c");

int smlc_CheckChallenge(struct smlc_chal *c)
{
    int ret;
    int r;

    if (c == 0)
        return 18;
    if (smlc.ev.type != 2) {
        ret = 1;
    } else if ((r = bt_os_strcmp(smlc.ev.str, c->type)) != 0) {
        ret = 18;
    } else if (bt_os_strcmp(smlc.ev.str, smlc_authMac) != 0) {
        ret = sml_SetCredData(c, c->out, c->outlen);
        if (ret == 0) {
            if (bt_os_memeq(smlc.ev.u.data, smlc.ev.len, c->nonce, c->noncelen) == 0)
                ret = 1;
            if (c->nonce != c->buf)
                internStarRec_PAL_free(c->nonce);
            c->nonce = 0;
        }
    }
    return ret;
}
