/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct CHBProxy {
    char m_0[16];
    int m_16;
};
void proxyTrack(CHBProxy *self, unsigned flags, int id, int a) __asm__("FUN_08094130");
void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");
static inline void putB(char *p, const char &v) { *p = v; }
static inline void putW(char *p, const short &v) { *(short *)p = v; }

char *newMsg09065998(CHBProxy *self, int kind) __asm__("FUN_09065074");
int req09065998(CHBProxy *self, int a, int b, int c) __asm__("FUN_09065998");

int req09065998(CHBProxy *self, int a, int b, int c)
{
    proxyTrack(self, 0x80000000, ++self->m_16, a);
    char *msg = newMsg09065998(self, 31);
    char *body = msg + 56;
    *(int *)(body + 484) = b;
    *(int *)(body + 488) = c;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg090661c8(CHBProxy *self, int kind) __asm__("FUN_09065074");
int assign090661c8(void *dst, const void *src) __asm__("FUN_0905865c");
int req090661c8(CHBProxy *self, int a, const int *p, const void *c) __asm__("FUN_090661c8");

int req090661c8(CHBProxy *self, int a, const int *p, const void *c)
{
    proxyTrack(self, 0x80000002, ++self->m_16, a);
    char *msg = newMsg090661c8(self, 44);
    char *body = msg + 56;
    *(int *)(body + 0x1ec) = *p;
    assign090661c8(body + 0x1f0, c);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0907064c(CHBProxy *self, int kind) __asm__("FUN_090705fc");
int assign0907064c(void *dst, const void *src) __asm__("FUN_08d66378");
int req0907064c(CHBProxy *self, int a, const void *c, char d, const int *e) __asm__("FUN_0907064c");

int req0907064c(CHBProxy *self, int a, const void *c, char d, const int *e)
{
    proxyTrack(self, 0x80000000, ++self->m_16, a);
    char *msg = newMsg0907064c(self, 0);
    char *body = msg + 56;
    assign0907064c(body, c);
    putB(msg + 64, d);
    *(int *)(body + 12) = *e;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg090708d0(CHBProxy *self, int kind) __asm__("FUN_090705fc");
int assign090708d0(void *dst, const void *src) __asm__("FUN_0855d10c");
int req090708d0(CHBProxy *self, int a, const int *p, const void *q, const int *e) __asm__("FUN_090708d0");

int req090708d0(CHBProxy *self, int a, const int *p, const void *q, const int *e)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    char *msg = newMsg090708d0(self, 1);
    char *body = msg + 56;
    *(int *)(body + 16) = *p;
    assign090708d0(msg + 76, q);
    *(int *)(body + 52) = *e;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0908034c(CHBProxy *self, int kind) __asm__("FUN_090802fc");
int req0908034c(CHBProxy *self, int a, short b) __asm__("FUN_0908034c");

int req0908034c(CHBProxy *self, int a, short b)
{
    proxyTrack(self, 0x80000000, ++self->m_16, a);
    char *msg = newMsg0908034c(self, 0);
    putW(msg + 56, b);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}
