/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

extern const char smlc_authBasic[] __asm__("s_082e5f80");

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int smlc_B64Decode(struct smlc_msg *out, struct smlc_msg *in, char *state) __asm__("FUN_080d8738");
int sml_SetCredData(struct smlc_chal *c, char *data, unsigned short len) __asm__("FUN_080d84d8");

int smlc_AuthStatus(struct smlc_dev *d, unsigned short code) __asm__("FUN_080d9ef4");

int smlc_AuthStatus(struct smlc_dev *d, unsigned short code)
{
    struct smlc_metInf *m;
    struct smlc_chal *c;
    int r;

    if (smlc.trace == 0) {
        smlc.trace++;
        m = d->chal;
        smlc.timeout = code;
        if (m != 0) {
            struct smlc_msg in;
            struct smlc_msg out;
            char state[5];

            bt_memset(state, 0, 5);
            if (m->nonceLen != 0) {
                in.data = m->nextNonce;
                in.len = m->nonceLen;
                out.len = 0;
                out.data = smlc.nonce;
                out.size = 20;
                out.pos = 0;
                in.pos = 0;
                smlc_B64Decode(&out, &in, state);
                smlc.noncelen = out.len > 15 ? 16 : (unsigned char)out.len;
            }
        }
        switch (code) {
        case 212:
            smlc.mode &= ~1;
        case 200:
            smlc.mode &= ~4;
            smlc.timeout = 200;
            break;
        case 401:
        case 407:
            smlc.mode |= 4;
            smlc.timeout = 401;
            c = (struct smlc_chal *)smlc.cred;
            smlc.op.chal = c;
            if (c != 0) {
                if (c->nonce != c->buf)
                    internStarRec_PAL_free(c->nonce);
                smlc.cred = 0;
            }
            smlc.ev.cred = 0;
            smlc.ev.u.n = 0;
            if (d->chal != 0 && d->chal->format != 0) {
                smlc.ev.str = d->chal->format;
                smlc.ev.rx = smlc.nonce;
                smlc.ev.u.n = smlc.noncelen;
            } else {
                smlc.ev.str = (char *)smlc_authBasic;
            }
            smlc_Notify(1, 200);
            if (smlc.flags & 8)
                return 2;
            break;
        default:
            if (code > 299 || code == 101) {
                smlc_StartTimer(code);
                return 1;
            }
            break;
        }
    }
    if (smlc.trace == 1)
        smlc.trace++;
    if (smlc.trace != 2)
        return 0;
    if (d->chal != 0 && d->chal->nonceLen != 0) {
        if (code == 200) {
            c = (struct smlc_chal *)smlc.cred;
            if (c->nonce != 0 && c->nonce != c->buf) {
                internStarRec_PAL_free(c->nonce);
                ((struct smlc_chal *)smlc.cred)->nonce = 0;
            }
            r = sml_SetCredData((struct smlc_chal *)smlc.cred, smlc.nonce, smlc.noncelen);
            if (r != 0)
                return r;
        }
    }
    smlc.trace++;
    if (smlc.timeout == 401 && (smlc.mode & 1))
        return 30;
    return 0;
}
