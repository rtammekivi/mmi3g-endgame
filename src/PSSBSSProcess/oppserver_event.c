/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppserver.h"

struct oppserver_ev {
    int type;
    void *data;
    unsigned int len;
    int c;
};

extern const char scp_msgEvNull[] __asm__("s_08386c88");

void *internStarRec_PAL_realloc(void *p, unsigned int n) __asm__("FUN_080488f8");

int oppserver_event(struct oppserver_ev *ev, struct oppserver *self) __asm__("FUN_081e2fd0");

int oppserver_event(struct oppserver_ev *ev, struct oppserver *self)
{
    int ret = 1;
    unsigned int n;
    void *p;

    do {
        SCP_CHECK_PTR(ev, 565, scp_msgEvNull, return 1)
    } while (oppserver_busy);
    do {
        SCP_CHECK_SELF(self, 566, return 1)
    } while (oppserver_busy);
    switch (ev->type) {
    case 2:
        if (self->doneCb) {
            self->doneCb(self->doneCtx, 0, self);
            self->doneCb = 0;
            self->doneCtx = 0;
        }
        break;
    case 3:
        if (self->doneCb) {
            self->doneCb(self->doneCtx, 1, self);
            self->doneCb = 0;
            self->doneCtx = 0;
        } else if (self->closeCb) {
            self->closeCb(self->closeCtx, 0);
            self->closeCb = 0;
            self->closeCtx = 0;
        }
        oppserver_closeIo(self);
        oppserver_delete(self);
        break;
    case 6:
        if (self->putCb)
            self->putCb(self->putCtx, (int)ev->data, ev->len, ev->c);
        break;
    case 7:
        if (self->cb7)
            self->cb7(self->ctx7);
        break;
    case 8:
        if (self->cb8)
            self->cb8(self->ctx8);
        break;
    case 4:
        n = self->len + ev->len;
        p = internStarRec_PAL_realloc(self->buf, n);
        if (p == 0)
            break;
        StarRec_PAL_memcpy((char *)p + self->len, ev->data, ev->len);
        self->buf = p;
        self->len = n;
        ret = 0;
        break;
    case 5:
        if (self->buf == 0)
            break;
        if (self->dataCb == 0)
            break;
        self->dataCb(self->dataCtx, self->buf, self->len);
        internStarRec_PAL_free(self->buf);
        self->buf = 0;
        self->len = 0;
        ret = 0;
        break;
    }
    return ret;
}
