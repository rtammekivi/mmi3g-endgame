/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing  -fno-rerun-cse-after-loop */
struct CHBProxy {
    char m_0[16];
    int m_16;
};

void proxyTrack(CHBProxy *self, unsigned flags, int id, int a) __asm__("FUN_08094130");
void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");
char *newMsg08f6a528(CHBProxy *self, int kind) __asm__("FUN_08f6a238");
int assign080641d0(void *dst, const void *src) __asm__("FUN_080641d0");
int assign08f6686c(void *dst, const void *src) __asm__("FUN_08f6686c");

struct Sub08f6a528 {
    char m_pad0[28];
    int m_1c;
    int m_20;
};

struct Body08f6a528 {
    char m_pad0[12];
    int m_c;
};

int req08f6a528(CHBProxy *self, int a, const void *s, int c, const int d, const int e, const void *const t) __asm__("FUN_08f6a528");

int req08f6a528(CHBProxy *self, int a, const void *s, int c, const int d, const int e, const void *const t)
{
    proxyTrack(self, 0x80000000, ++self->m_16, a);
    char *msg = newMsg08f6a528(self, 11);
    char *sub = msg + 56;
    assign080641d0(sub + 0x394, s);
    Sub08f6a528 *q = (Sub08f6a528 *)(sub + 0x37c);
    q->m_1c = c;
    q->m_20 = d;
    Body08f6a528 *body = (Body08f6a528 *)(msg + 120);
    body->m_c = e;
    assign08f6686c(sub + 0x3a0, t);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}
