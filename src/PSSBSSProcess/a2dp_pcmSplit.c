/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "a2dpconn.h"

int a2dp_pcmSplit(struct a2dp_buf *src, struct a2dp_buf *left, struct a2dp_buf *right) __asm__("FUN_08203724");
int a2dp_pcmJoin(struct a2dp_buf *left, struct a2dp_buf *right, struct a2dp_buf *dst) __asm__("FUN_082037ba");

int a2dp_pcmSplit(struct a2dp_buf *src, struct a2dp_buf *left, struct a2dp_buf *right)
{
    int ret = 0;
    int odd = 0;
    short *s;
    short *l;
    short *r;
    unsigned short i;
    unsigned int len;

    if (src == 0)
        ret = 11;
    else if (left == 0)
        ret = 11;
    else if (right == 0)
        ret = 11;
    else {
        len = src->len;
        if ((len >> 1) % 2)
            odd = 1;
        s = src->data;
        l = left->data;
        r = right->data;
        for (i = 0; i < len >> 2; i++) {
            l[i] = s[i * 2];
            r[i] = s[i * 2 + 1];
        }
        if (odd == 1) {
            l[i] = s[i * 2];
            r[i] = s[i * 2];
        }
        left->len = i * 2;
        right->len = i * 2;
    }
    return ret;
}

int a2dp_pcmJoin(struct a2dp_buf *left, struct a2dp_buf *right, struct a2dp_buf *dst)
{
    int ret = 0;
    short *l;
    short *r;
    short *d;
    unsigned short i;
    unsigned short n;

    if (left == 0)
        ret = 11;
    else if (right == 0)
        ret = 11;
    else if (dst == 0)
        ret = 11;
    else {
        l = left->data;
        r = right->data;
        d = dst->data;
        if (left->len == right->len) {
            n = left->len >> 1;
            for (i = 0; i < n; i++) {
                d[i * 2] = l[i];
                d[i * 2 + 1] = r[i];
            }
            dst->len = i * 4;
        } else if (left->len > right->len) {
            n = right->len >> 1;
            for (i = 0; i < n; i++) {
                d[i * 2] = l[i];
                d[i * 2 + 1] = r[i];
            }
            for (i = n; i < right->len >> 1; i++) {
                d[i * 2] = l[i];
                d[i * 2 + 1] = l[i];
            }
            dst->len = i * 4;
        } else {
            n = left->len >> 1;
            for (i = 0; i < n; i++) {
                d[i * 2] = l[i];
                d[i * 2 + 1] = r[i];
            }
            for (i = n; i < right->len >> 1; i++) {
                d[i * 2] = r[i];
                d[i * 2 + 1] = r[i];
            }
            dst->len = i * 4;
        }
    }
    return ret;
}
