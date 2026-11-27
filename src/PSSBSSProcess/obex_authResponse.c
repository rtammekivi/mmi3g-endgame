/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

struct obex_authResp {
    unsigned char opts;
    char pad1[3];
    const unsigned char *password;
    unsigned char passwordLen;
    char pad9[3];
    const unsigned char *user;
    unsigned char userLen;
};

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void obex_md5(unsigned char *digest, const unsigned char *data, unsigned short len) __asm__("FUN_0823210c");
int obex_authResponse(struct obex *o, struct obex_authResp *resp, unsigned char *digest) __asm__("FUN_08231168");

int obex_authResponse(struct obex *o, struct obex_authResp *resp, unsigned char *digest)
{
    unsigned char n;
    unsigned short len;

    obex_lock();
    if (o == 0 || resp == 0) {
        obex_unlock();
        return 0;
    }
    n = (resp->userLen != 0 ? resp->userLen + 2 : 0) + (resp->opts != 0 ? 21 : 18);
    len = n + 3;
    if (!obex_fits(o, len)) {
        obex_unlock();
        return 0;
    }
    o->buf[o->f124++] = 0x4d;
    o->buf[o->f124++] = len >> 8;
    o->buf[o->f124++] = len;
    o->buf[o->f124++] = 0;
    o->buf[o->f124++] = 16;
    obex_md5(o->buf + o->f124, resp->password, resp->passwordLen);
    if (digest != 0)
        bt_memcpy(digest, o->buf + o->f124, 16);
    o->f124 += 16;
    if (resp->opts != 0) {
        o->buf[o->f124++] = 1;
        o->buf[o->f124++] = 1;
        o->buf[o->f124++] = resp->opts;
    }
    if (resp->userLen != 0) {
        o->buf[o->f124++] = 2;
        o->buf[o->f124++] = resp->userLen;
        bt_memcpy(o->buf + o->f124, resp->user, resp->userLen);
        o->f124 += resp->userLen;
    }
    obex_unlock();
    return 1;
}
