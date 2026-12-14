/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct CHBProxy {
    char m_0[16];
    int m_16;
};
void proxyTrack(CHBProxy *self, unsigned flags, int id, int a) __asm__("FUN_08094130");
void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");

char *newMsg0906b8c0(CHBProxy *self, int kind) __asm__("FUN_0906b590");
int assign0906b8c0(void *dst, const void *src) __asm__("FUN_080d6bd4");
int req0906b8c0(CHBProxy *self, int a, int b, int c, const void *const d) __asm__("FUN_0906b8c0");

int req0906b8c0(CHBProxy *self, int a, int b, int c, const void *const d)
{
    proxyTrack(self, 0x80000004, ++self->m_16, a);
    char *msg = newMsg0906b8c0(self, 3);
    char *body = msg + 56;
    *(int *)(body + 4) = b;
    *(int *)(body + 8) = c;
    assign0906b8c0(msg + 68, d);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0906b934(CHBProxy *self, int kind) __asm__("FUN_0906b590");
int assign0906b934(void *dst, const void *src) __asm__("FUN_080d6bd4");
int req0906b934(CHBProxy *self, int a, int b, int c, const void *const d) __asm__("FUN_0906b934");

int req0906b934(CHBProxy *self, int a, int b, int c, const void *const d)
{
    proxyTrack(self, 0x80000003, ++self->m_16, a);
    char *msg = newMsg0906b934(self, 2);
    char *body = msg + 56;
    *(int *)(body + 4) = b;
    *(int *)(body + 8) = c;
    assign0906b934(msg + 68, d);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0906b9a8(CHBProxy *self, int kind) __asm__("FUN_0906b590");
int assign0906b9a8(void *dst, const void *src) __asm__("FUN_080d6bd4");
int req0906b9a8(CHBProxy *self, int a, int b, int c, const void *const d) __asm__("FUN_0906b9a8");

int req0906b9a8(CHBProxy *self, int a, int b, int c, const void *const d)
{
    proxyTrack(self, 0x80000002, ++self->m_16, a);
    char *msg = newMsg0906b9a8(self, 1);
    char *body = msg + 56;
    *(int *)(body + 4) = b;
    *(int *)(body + 8) = c;
    assign0906b9a8(msg + 68, d);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}
