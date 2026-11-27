/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

int a2dp_bufCopy(struct a2dp_buf *src, struct a2dp_buf *dst) __asm__("FUN_082036b0");

int a2dp_bufCopy(struct a2dp_buf *src, struct a2dp_buf *dst)
{
    int ret = 0;
    unsigned short n;

    if (src == 0)
        ret = 11;
    else if (dst == 0)
        ret = 11;
    else if (src->len <= dst->cap) {
        StarRec_PAL_memcpy(dst->data, src->data, src->len);
        dst->len = src->len;
    } else {
        ret = 17;
        n = src->len - dst->len;
        StarRec_PAL_memcpy(dst->data, src->data, n);
        dst->len = n;
    }
    return ret;
}
