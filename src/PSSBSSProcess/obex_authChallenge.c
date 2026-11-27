/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

struct obex_authChal {
    const unsigned char *password;
    unsigned char passwordLen;
    char pad5[3];
    const unsigned char *realm;
    unsigned char realmLen;
};

struct obex_authCheck {
    const unsigned char *nonce;
    const unsigned char *digest;
    const unsigned char *password;
    unsigned char passwordLen;
};

struct MD5_CTX {
    unsigned int buf[4];
    unsigned int bits[2];
    unsigned char in[64];
};

struct obex_tag {
    unsigned char id;
    unsigned char len;
    char pad2[2];
    const unsigned char *data;
    unsigned char dataLen;
};

struct obex_authChalInfo {
    unsigned char realm[0xff];
    unsigned char realmLen;
    unsigned char opts;
    unsigned char nonce[16];
};

struct obex_authRespInfo {
    unsigned char user[20];
    unsigned char userLen;
    unsigned char nonce[16];
    unsigned char digest[16];
};

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int bt_os_memeq(const void *a, unsigned short alen, const void *b, unsigned short blen) __asm__("FUN_081d5c4c");
int obex_nextTag(struct obex *o, struct obex_tag *t) __asm__("FUN_081e408c");
int obex_parseAuthChallenge(struct obex *o, struct obex_authChalInfo *out) __asm__("FUN_082314a0");
int obex_parseAuthResponse(struct obex *o, struct obex_authRespInfo *out) __asm__("FUN_0823158c");
int obex_authCheck(struct obex_authCheck *v) __asm__("FUN_08231670");
void MD5Init(struct MD5_CTX *ctx) __asm__("FUN_0823172c");
void MD5Update(struct MD5_CTX *ctx, const unsigned char *buf, unsigned short len) __asm__("FUN_08231f8c");
void MD5Final(unsigned char *digest, struct MD5_CTX *ctx) __asm__("FUN_08232048");
int obex_authChallenge(struct obex *o, struct obex_authChal *ch, unsigned char *nonce) __asm__("FUN_082312fc");


int obex_authChallenge(struct obex *o, struct obex_authChal *ch, unsigned char *nonce)
{
    struct MD5_CTX ctx;
    unsigned char n;
    unsigned short len;

    obex_lock();
    if (o == 0 || ch == 0 || nonce == 0) {
        obex_unlock();
        return 0;
    }
    n = ch->realmLen != 0 ? ch->realmLen + 38 : 36;
    len = n + 3;
    if (!obex_fits(o, len)) {
        obex_unlock();
        return 0;
    }
    o->buf[o->f124++] = 0x4e;
    o->buf[o->f124++] = len >> 8;
    o->buf[o->f124++] = len;
    o->buf[o->f124++] = 0;
    o->buf[o->f124++] = 16;
    MD5Init(&ctx);
    MD5Update(&ctx, nonce, 16);
    MD5Update(&ctx, (const unsigned char *)":", 1);
    MD5Update(&ctx, ch->password, ch->passwordLen);
    MD5Final(o->buf + o->f124, &ctx);
    o->f124 += 16;
    if (ch->realmLen != 0) {
        o->buf[o->f124++] = 1;
        o->buf[o->f124++] = ch->realmLen;
        bt_memcpy(o->buf + o->f124, ch->realm, ch->realmLen);
        o->f124 += ch->realmLen;
    }
    o->buf[o->f124++] = 2;
    o->buf[o->f124++] = 16;
    bt_memcpy(o->buf + o->f124, nonce, 16);
    o->f124 += 16;
    obex_unlock();
    return 1;
}

int obex_parseAuthChallenge(struct obex *o, struct obex_authChalInfo *out)
{
    struct obex_tag t;
    unsigned short n;
    int m;

    if (o == 0 || out == 0)
        return 0;
    if (o->ch.f14 == 0)
        out->realmLen = 0;
    while (obex_nextTag(o, &t)) {
        switch (t.id) {
        case 0:
            if (t.len == 16)
                bt_memcpy(out->nonce, t.data, t.dataLen);
            break;
        case 1:
            if (t.len == 1)
                out->opts = *t.data;
            break;
        case 2:
            m = 0xff - out->realmLen;
            if (m > t.dataLen)
                m = t.dataLen;
            n = m;
            bt_memcpy(out->realm + out->realmLen, t.data, n);
            out->realmLen += n;
            break;
        }
    }
    return o->ch.fa == 0;
}

int obex_parseAuthResponse(struct obex *o, struct obex_authRespInfo *out)
{
    struct obex_tag t;
    unsigned short n;
    int m;

    if (o == 0 || out == 0)
        return 0;
    if (o->ch.f14 == 0)
        out->userLen = 0;
    while (obex_nextTag(o, &t)) {
        switch (t.id) {
        case 0:
            if (t.len == 16)
                bt_memcpy(out->digest, t.data, t.dataLen);
            break;
        case 1:
            m = 20 - out->userLen;
            if (m > t.dataLen)
                m = t.dataLen;
            n = m;
            bt_memcpy(out->user + out->userLen, t.data, n);
            out->userLen += n;
            break;
        case 2:
            if (t.len == 16)
                bt_memcpy(out->nonce, t.data, t.dataLen);
            break;
        }
    }
    return o->ch.fa == 0;
}

int obex_authCheck(struct obex_authCheck *v)
{
    struct MD5_CTX ctx;
    unsigned char digest[16];

    if (v == 0)
        return 0;
    MD5Init(&ctx);
    MD5Update(&ctx, v->nonce, 16);
    MD5Update(&ctx, (const unsigned char *)":", 1);
    MD5Update(&ctx, v->password, v->passwordLen);
    MD5Final(digest, &ctx);
    return bt_os_memeq(digest, 16, v->digest, 16);
}

