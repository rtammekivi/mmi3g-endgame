#include <stdint.h>
#include "stream_reader.h"

uint64_t reader_seek_calc(int whence, int64_t off, int64_t *out, int64_t cur, int64_t size);

int reader_seek(struct sr_pad *p, int64_t t, int whence, int64_t off)
{
    struct sr_ops *ops = p->ops;
    struct sr_src *src = ops->src;
    int64_t pos;
    int rc;

    if (!(p->f458 & 0xc)) {
        rc = reader_seek_calc(whence, off, &pos, ops->f40, ops->pos);
    } else if (ops->seektime != NULL) {
        rc = (*(int (**)(struct sr_src *, int64_t))ops->seektime)(src, t);
        if (rc == 0)
            rc = reader_seek_calc(whence, off, &pos, p->ops->f40, p->ops->pos);
    } else {
        pos = src->vt->seek(src->cookie, off, whence);
        if (pos >= 0)
            rc = 0;
        else
            rc = 22;
    }
    if (rc == 0) {
        p->ops->f40 = pos;
        p->ops->f50 = t;
    }
    return rc;
}
