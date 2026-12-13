/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct CHBProxy {
    char m_0[16];
    int m_16;
};
void proxyTrack(CHBProxy *self, unsigned flags, int id, int a) __asm__("FUN_08094130");
void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");
static inline void putB(char *p, const char &v) { *p = v; }

char *newMsg091a0540(CHBProxy *self, int kind) __asm__("FUN_091a0278");
int req091a0540(CHBProxy *self, int a, int b, int c, const int d) __asm__("FUN_091a0540");

int req091a0540(CHBProxy *self, int a, int b, int c, const int d)
{
    proxyTrack(self, 0x8000000a, ++self->m_16, a);
    char *msg = newMsg091a0540(self, 8);
    char *body = msg + 56;
    *(int *)(body + 44) = b;
    *(int *)(body + 48) = c;
    *(int *)(body + 52) = d;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg091a83f0(CHBProxy *self, int kind) __asm__("FUN_091a81a8");
int req091a83f0(CHBProxy *self, int a, const int *b, const int *c) __asm__("FUN_091a83f0");

int req091a83f0(CHBProxy *self, int a, const int *b, const int *c)
{
    proxyTrack(self, 0x80000005, ++self->m_16, a);
    char *msg = newMsg091a83f0(self, 5);
    char *body = msg + 56;
    *(int *)(body + 16) = *b;
    *(int *)(body + 20) = *c;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

int req091a84b8(CHBProxy *self, int a, char b) __asm__("FUN_091a84b8");

int req091a84b8(CHBProxy *self, int a, char b)
{
    proxyTrack(self, 0x80000007, ++self->m_16, a);
    char *msg = newMsg091a83f0(self, 7);
    char *body = msg + 56;
    putB(body + 28, b);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

int assign091a8298(void *dst, const void *src) __asm__("FUN_080641d0");
int req091a8298(CHBProxy *self, int a, const void *b, const void *c, const int *d) __asm__("FUN_091a8298");

int req091a8298(CHBProxy *self, int a, const void *b, const void *c, const int *d)
{
    proxyTrack(self, 0x80000002, ++self->m_16, a);
    char *msg = newMsg091a83f0(self, 2);
    char *body = msg + 56;
    assign091a8298(body + 4, b);
    assign091a8298(body + 8, c);
    *(int *)(body + 12) = *d;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

int req091a831c(CHBProxy *self, int a, const void *b, const void *c, const int *d) __asm__("FUN_091a831c");

int req091a831c(CHBProxy *self, int a, const void *b, const void *c, const int *d)
{
    proxyTrack(self, 0x80000003, ++self->m_16, a);
    char *msg = newMsg091a83f0(self, 3);
    char *body = msg + 56;
    assign091a8298(body + 4, b);
    assign091a8298(body + 8, c);
    *(int *)(body + 16) = *d;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}
