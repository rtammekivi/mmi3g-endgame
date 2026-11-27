/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcMsg {
    char *data;
    unsigned int len;
    unsigned int pos;
};

struct RcSrv {
    char pad0[0xec];
    char q1[0x348 - 0xec];
    char q2[0x5a8 - 0x348];
    struct RcMsg cur;
    char pad5b4[0x5bc - 0x5b4];
    int more;
};

void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n) __asm__("FUN_08048e38");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int MsgQ_Get(void *q, void *msg) __asm__("FUN_081595b4");
unsigned int sRemoteCtrl_ReadMsgs(struct RcSrv *s, char *buf) __asm__("FUN_080fef88");

unsigned int sRemoteCtrl_ReadMsgs(struct RcSrv *s, char *buf)
{
    unsigned int total = 0;
    unsigned int n;
    int again;

    do {
        again = 0;
        if (s->cur.data == 0) {
            StarRec_PAL_memset(&s->cur, 0, 8);
            s->cur.pos = 0;
            if (MsgQ_Get(s->q1, &s->cur) == 0)
                MsgQ_Get(s->q2, &s->cur);
        }
        if (s->cur.data != 0) {
            n = s->cur.len - s->cur.pos;
            if (n > 0x294 - total)
                n = 0x294 - total;
            StarRec_PAL_memcpy(buf + total, s->cur.data + s->cur.pos, n);
            total += n;
            s->cur.pos += n;
        }
        if (s->more != 0 && total < 0x294 && s->cur.data != 0)
            again = 1;
        if (s->cur.pos == s->cur.len) {
            internStarRec_PAL_free(s->cur.data);
            s->cur.data = 0;
        }
    } while (again);
    return total;
}
