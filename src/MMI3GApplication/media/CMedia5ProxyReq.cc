/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

void proxyTrack(CHBProxy *self, unsigned flags, int id, int a) __asm__("FUN_08094130");
void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");
int assign80641d0(void *dst, const void *src) __asm__("FUN_080641d0");

char *newMsg08f6a318(CHBProxy *self, int kind) __asm__("FUN_08f6a238");
int req08f6a318(CHBProxy *self, int a, const void *p, const int *q) __asm__("FUN_08f6a318");

int req08f6a318(CHBProxy *self, int a, const void *p, const int *q)
{
    proxyTrack(self, 0x80000007, ++self->m_16, a);
    char *msg = newMsg08f6a318(self, 27);
    char *body = msg + 56;
    assign80641d0(msg + 84, p);
    *(int *)(body + 32) = *q;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08f64398(CHBProxy *self, int kind) __asm__("FUN_08f6401c");
int req08f64398(CHBProxy *self, int a, const void *p, const void *q, const int *r) __asm__("FUN_08f64398");

int req08f64398(CHBProxy *self, int a, const void *p, const void *q, const int *r)
{
    proxyTrack(self, 0x80000004, ++self->m_16, a);
    char *msg = newMsg08f64398(self, 12);
    char *body = msg + 56;
    assign80641d0(msg + 96, p);
    assign80641d0(msg + 76, q);
    *(int *)(body + 52) = *r;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

int req08f6441c(CHBProxy *self, int a, int b, const void *c, const void *d, const void *e) __asm__("FUN_08f6441c");

int req08f6441c(CHBProxy *self, int a, int b, const void *c, const void *d, const void *e)
{
    proxyTrack(self, 0x80000006, ++self->m_16, a);
    char *msg = newMsg08f64398(self, 21);
    char *body = msg + 56;
    *(int *)(body + 56) = b;
    assign80641d0(msg + 116, c);
    assign80641d0(msg + 120, d);
    assign80641d0(msg + 124, e);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

int req08f640e8(CHBProxy *self, int a, const void *p, int q, int r) __asm__("FUN_08f640e8");

int req08f640e8(CHBProxy *self, int a, const void *p, int q, int r)
{
    proxyTrack(self, 0x80000005, ++self->m_16, a);
    char *msg = newMsg08f64398(self, 13);
    char *body = msg + 56;
    assign80641d0(body, p);
    *(int *)(body + 12) = r;
    *(int *)(body + 8) = q;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

int req08f641a4(CHBProxy *self, int a, const void *p, const void *q, const void *r, int s, int t) __asm__("FUN_08f641a4");

int req08f641a4(CHBProxy *self, int a, const void *p, const void *q, const void *r, int s, int t)
{
    proxyTrack(self, 0x80000000, ++self->m_16, a);
    char *msg = newMsg08f64398(self, 0);
    char *body = msg + 56;
    assign80641d0(msg + 72, p);
    assign80641d0(msg + 76, q);
    assign80641d0(msg + 80, r);
    *(int *)(body + 28) = s;
    *(int *)(body + 32) = t;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}
