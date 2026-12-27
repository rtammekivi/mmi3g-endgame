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
    unsigned char b[4];
    unsigned char cnt;
};

extern const unsigned char b64tab[] __asm__("d_083a08ac");

int sml_b64Encode(struct sml_buf *out, struct sml_buf *in, struct sml_b64 *sv, int last) __asm__("FUN_080d76dc");

int sml_b64Encode(struct sml_buf *out, struct sml_buf *in, struct sml_b64 *sv, int last)
{
    unsigned char tmp[4];
    unsigned char i;

    if (in == 0)
        goto encode;
    while (in->len > in->pos) {
        int d = in->len - in->pos;
        unsigned short n;
        if (d > (unsigned short)(3 - sv->cnt))
            d = (unsigned short)(3 - sv->cnt);
        n = (unsigned short)d;
        for (i = sv->cnt; n != 0; n--, i++) {
            sv->b[i] = in->data[in->pos++];
            sv->cnt++;
        }
    encode:
        if (out->len + 4 > out->size || (sv->cnt <= 2 && !last))
            return 0;
        tmp[0] = sv->b[0] >> 2;
        tmp[1] = (sv->b[0] & 3) << 4;
        if (sv->cnt > 1) {
            tmp[1] += sv->b[1] >> 4;
            tmp[2] = (sv->b[1] & 15) << 2;
        } else {
            tmp[2] = 64;
        }
        if (sv->cnt > 2) {
            tmp[2] += sv->b[2] >> 6;
            tmp[3] = sv->b[2] & 63;
        } else {
            tmp[3] = 64;
        }
        for (i = 0; i < 4; i++)
            out->data[out->len++] = b64tab[tmp[i]];
        sv->cnt = 0;
        if (in == 0)
            break;
    }
    return 1;
}
