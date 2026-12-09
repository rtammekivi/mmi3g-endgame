/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SermuxFrame {
    int state;
    int f4;
    unsigned char buf[0xbc];
    unsigned char *wp;
    unsigned char dlci;
    unsigned int len;
    unsigned int left;
};

struct Sermux {
    void *owner;
    void *chan[5];
    char pad18[0x20 - 0x18];
    struct SermuxFrame rx;
    char link[0x234 - 0xf4];
    unsigned long errors;
};

void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
unsigned char Sermux_CalcFCS(const unsigned char *p, int len) __asm__("FUN_0815d17c");
void Sermux_GetFlowState(void *p, unsigned int len, int cmd, unsigned char *out) __asm__("FUN_0815e66a");
void Sermux_DispatchFrame(struct Sermux *m, unsigned int dlci, unsigned char *buf, unsigned int len) __asm__("FUN_0815ce48");

void Sermux_Receive(struct Sermux *m, unsigned char *buf, unsigned int len) __asm__("FUN_0815cf18");

void Sermux_Receive(struct Sermux *m, unsigned char *buf, unsigned int len)
{
    struct SermuxFrame *f = &m->rx;
    unsigned char out[0xc0];
    unsigned int step;
    unsigned int n;
    unsigned char fcs;

    while (len != 0) {
        step = 1;
        switch (f->state) {
        case 0:
            if (*buf == 0xf9) {
                f->f4 = 0;
                f->wp = f->buf;
                f->state = 1;
            } else if (++m->errors > 5)
                m->errors = 0;
            break;
        case 1: {
            unsigned int d;

            if (*buf == 0xf9)
                break;
            d = *buf >> 2;
            if (d <= 61) {
                *f->wp = *buf;
                f->wp++;
                f->dlci = d;
                f->state = 2;
                break;
            }
            f->state = 0;
            if (++m->errors > 5)
                m->errors = 0;
            break;
        }
        case 2:
            *f->wp = *buf;
            f->wp++;
            f->state = 3;
            break;
        case 3:
            *f->wp = *buf;
            f->wp++;
            n = *buf >> 1;
            if (*buf & 1) {
                if (n != 0) {
                    if (n > 180) {
                        f->state = 0;
                        if (++m->errors > 5)
                            m->errors = 0;
                    } else
                        f->state = 5;
                } else
                    f->state = 6;
            } else
                f->state = 4;
            f->len = n;
            f->left = n;
            break;
        case 4:
            *f->wp = *buf;
            f->wp++;
            n = ((*buf >> 1) << 7) + f->len;
            if (n != 0) {
                if (n > 180) {
                    if (++m->errors > 5)
                        m->errors = 0;
                    f->state = 0;
                } else
                    f->state = 5;
            } else
                f->state = 6;
            f->len = n;
            f->left = n;
            break;
        case 5:
            if (len >= f->left) step = f->left; else step = len;
            StarRec_PAL_memcpy(f->wp, buf, step);
            f->wp += step;
            f->left -= step;
            if (f->left == 0)
                f->state = 6;
            break;
        case 6:
            *f->wp = *buf;
            f->wp++;
            n = f->len > 127 ? 4 : 3;
            fcs = Sermux_CalcFCS(f->buf, n);
            n = f->wp - f->buf;
            if (fcs == *buf) {
                Sermux_GetFlowState(f->buf, n, 0, out);
                m->errors = 0;
                Sermux_DispatchFrame(m, f->dlci, f->buf, n);
            } else if (++m->errors > 5)
                m->errors = 0;
            f->state = 0;
            break;
        default:
            f->state = 0;
            break;
        }
        len -= step;
        buf += step;
    }
}
