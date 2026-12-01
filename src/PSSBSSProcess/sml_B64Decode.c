/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sml_buf {
    char pad00[8];
    unsigned short len;
    unsigned short pos;
    unsigned short size;
    char pad0e[2];
    unsigned char *data;
};

struct sml_b64 {
    unsigned char q[4];
    unsigned char n;
};

int sml_B64Decode(struct sml_buf *out, struct sml_buf *in, struct sml_b64 *st) __asm__("FUN_080d8738");

int sml_B64Decode(struct sml_buf *out, struct sml_buf *in, struct sml_b64 *st)
{
    unsigned char *p;
    unsigned char n;
    unsigned char c;
    unsigned char v;
    unsigned char *q;
    struct sml_buf *a;

    p = out->data + out->len;
    while (p + 3 <= out->data + out->size) {
        a = in;
        n = st->n;
        q = st->q;
        if (n < 4) {
        while (a->pos < a->len) {
            c = a->data[a->pos++];
            if ((unsigned char)(c - 'A') <= 25)
                v = c - 'A';
            else if ((unsigned char)(c - 'a') <= 25)
                v = c - 'a' + 26;
            else if ((unsigned char)(c - '0') <= 9)
                v = c - '0' + 52;
            else if (c == '+')
                v = 62;
            else if (c == '/')
                v = 63;
            else if (c == '=')
                v = 64;
            else
                continue;
            q[n++] = v;
            if (n == 4)
                break;
        }
        }
        st->n = n;
        if (n != 4)
            break;
        *p++ = (st->q[0] << 2) | (st->q[1] >> 4);
        if (st->q[2] != 64) {
            *p++ = (st->q[1] << 4) | (st->q[2] >> 2);
            if (st->q[3] != 64)
                *p++ = (st->q[2] << 6) | st->q[3];
        }
        st->n = 0;
    }
    { unsigned char *d = out->data; unsigned short *lp = &out->len; *lp = p - d; }
    __asm__ volatile ("" : : "r" (out));
    return st->n == 0;
}
