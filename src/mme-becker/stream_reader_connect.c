#include "stream_reader.h"

struct sr_sink {
    int pad[2];
    int (*query)(int, int *, int *);
};

int MmfAllocateMraPool(void *pool, int size, int n);

int stream_reader_pad_connect(struct sr_pad *p, struct sr_sink *sink, int id)
{
    int one;
    int size;
    int count;
    int64_t pos;
    int rc;

    if (p == 0 || p->cookie == 0 || sink == 0 || id == 0)
        return 22;
    if ((p->fc & 1) == 0)
        return 0xfae;
    if ((p->fc & 8) == 0)
        return 0xfb1;
    if (p->ops->src != 0) {
        pos = p->ops->src->vt->tell(p->ops->src->cookie);
        if (pos >= 0)
            p->ops->f40 = pos;
        if (p->ops->res != 0) {
            one = 1;
            ((int (*)(void *, const char *, int *))p->ops->res[1])(p->ops->src->cookie, "StreamerEnableReadRetry", &one);
        }
    }
    p->ops->f10 = sink;
    p->ops->fc = id;
    rc = sink->query(id, &size, &count);
    if (rc == 0)
        rc = MmfAllocateMraPool(&p->ops->f8, size, 50);
    return rc;
}
