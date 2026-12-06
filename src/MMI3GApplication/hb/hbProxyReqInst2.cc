/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing  -fno-rerun-cse-after-loop */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

void proxyTrack(CHBProxy *self, unsigned flags, int id, int a) __asm__("FUN_08094130");
void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");

char *newMsg081060cc(CHBProxy *self, int kind) __asm__("FUN_08105c90");
int assign081060cc(void *dst, const void *src) __asm__("FUN_0834498c");
int req081060cc(CHBProxy *self, int a, const void *p) __asm__("FUN_081060cc");

int req081060cc(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000004, ++self->m_16, a);
    char *msg = newMsg081060cc(self, 13);
    assign081060cc(msg + 208, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08106204(CHBProxy *self, int kind) __asm__("FUN_08105c90");
int assign08106204(void *dst, const void *src) __asm__("FUN_0834498c");
int req08106204(CHBProxy *self, int a, const void *p) __asm__("FUN_08106204");

int req08106204(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    char *msg = newMsg08106204(self, 4);
    assign08106204(msg + 208, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08176640(CHBProxy *self, int kind) __asm__("FUN_081755c0");
int assign08176640(void *dst, const void *src) __asm__("FUN_0834498c");
int req08176640(CHBProxy *self, int a, const void *p) __asm__("FUN_08176640");

int req08176640(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000006, ++self->m_16, a);
    char *msg = newMsg08176640(self, 40);
    assign08176640(msg + 584, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg084542ac(CHBProxy *self, int kind) __asm__("FUN_084541dc");
int req084542ac(CHBProxy *self, int a, const int *p) __asm__("FUN_084542ac");

int req084542ac(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000003, ++self->m_16, a);
    char *msg = newMsg084542ac(self, 1);
    char *body = msg + 56;
    *(int *)(body + 16) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg084560d8(CHBProxy *self, int kind) __asm__("FUN_08455fd8");
int req084560d8(CHBProxy *self, int a, const int *p) __asm__("FUN_084560d8");

int req084560d8(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000000, ++self->m_16, a);
    char *msg = newMsg084560d8(self, 2);
    char *body = msg + 56;
    *(int *)(body + 16) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0848a93c(CHBProxy *self, int kind) __asm__("FUN_0848a664");
int assign0848a93c(void *dst, const void *src) __asm__("FUN_080641d0");
int req0848a93c(CHBProxy *self, int a, const void *p) __asm__("FUN_0848a93c");

int req0848a93c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x8000000b, ++self->m_16, a);
    char *msg = newMsg0848a93c(self, 9);
    assign0848a93c(msg + 100, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0848ac88(CHBProxy *self, int kind) __asm__("FUN_0848a664");
int assign0848ac88(void *dst, const void *src) __asm__("FUN_08489fe8");
int req0848ac88(CHBProxy *self, int a, const void *p) __asm__("FUN_0848ac88");

int req0848ac88(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000009, ++self->m_16, a);
    char *msg = newMsg0848ac88(self, 7);
    assign0848ac88(msg + 80, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg084d837c(CHBProxy *self, int kind) __asm__("FUN_084d79dc");
int req084d837c(CHBProxy *self, int a, const int *p) __asm__("FUN_084d837c");

int req084d837c(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000032, ++self->m_16, a);
    char *msg = newMsg084d837c(self, 41);
    char *body = msg + 120;
    *(int *)(body + 40) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08731bbc(CHBProxy *self, int kind) __asm__("FUN_087319a4");
int req08731bbc(CHBProxy *self, int a, const int *p) __asm__("FUN_08731bbc");

int req08731bbc(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000005, ++self->m_16, a);
    char *msg = newMsg08731bbc(self, 3);
    char *body = msg + 56;
    *(int *)(body + 16) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08731ff8(CHBProxy *self, int kind) __asm__("FUN_087319a4");
int req08731ff8(CHBProxy *self, int a, const int *p) __asm__("FUN_08731ff8");

int req08731ff8(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x8000000b, ++self->m_16, a);
    char *msg = newMsg08731ff8(self, 14);
    char *body = msg + 120;
    *(int *)(body + 60) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0895d8d0(CHBProxy *self, int kind) __asm__("FUN_0895d830");
int assign0895d8d0(void *dst, const void *src) __asm__("FUN_080641d0");
int req0895d8d0(CHBProxy *self, int a, const void *p) __asm__("FUN_0895d8d0");

int req0895d8d0(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    char *msg = newMsg0895d8d0(self, 1);
    assign0895d8d0(msg + 60, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0895d9ac(CHBProxy *self, int kind) __asm__("FUN_0895d830");
int req0895d9ac(CHBProxy *self, int a, const int *p) __asm__("FUN_0895d9ac");

int req0895d9ac(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000004, ++self->m_16, a);
    char *msg = newMsg0895d9ac(self, 3);
    char *body = msg + 56;
    *(int *)(body + 8) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08f642b4(CHBProxy *self, int kind) __asm__("FUN_08f6401c");
int assign08f642b4(void *dst, const void *src) __asm__("FUN_080641d0");
int req08f642b4(CHBProxy *self, int a, const void *p) __asm__("FUN_08f642b4");

int req08f642b4(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000002, ++self->m_16, a);
    char *msg = newMsg08f642b4(self, 10);
    assign08f642b4(msg + 96, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08fb2b1c(CHBProxy *self, int kind) __asm__("FUN_08fb29ac");
int assign08fb2b1c(void *dst, const void *src) __asm__("FUN_08f6e78c");
int req08fb2b1c(CHBProxy *self, int a, const void *p) __asm__("FUN_08fb2b1c");

int req08fb2b1c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000002, ++self->m_16, a);
    char *msg = newMsg08fb2b1c(self, 12);
    assign08fb2b1c(msg + 60, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08fb2c0c(CHBProxy *self, int kind) __asm__("FUN_08fb29ac");
int assign08fb2c0c(void *dst, const void *src) __asm__("FUN_08f6e78c");
int req08fb2c0c(CHBProxy *self, int a, const void *p) __asm__("FUN_08fb2c0c");

int req08fb2c0c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000008, ++self->m_16, a);
    char *msg = newMsg08fb2c0c(self, 16);
    assign08fb2c0c(msg + 108, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg091258fc(CHBProxy *self, int kind) __asm__("FUN_091258a8");
int assign091258fc(void *dst, const void *src) __asm__("FUN_085be3e0");
int req091258fc(CHBProxy *self, int a, const void *p) __asm__("FUN_091258fc");

int req091258fc(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    char *msg = newMsg091258fc(self, 1);
    assign091258fc(msg + 56, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg09125c10(CHBProxy *self, int kind) __asm__("FUN_091258a8");
int assign09125c10(void *dst, const void *src) __asm__("FUN_080641d0");
int req09125c10(CHBProxy *self, int a, const void *p) __asm__("FUN_09125c10");

int req09125c10(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000005, ++self->m_16, a);
    char *msg = newMsg09125c10(self, 7);
    assign09125c10(msg + 420, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg09125e8c(CHBProxy *self, int kind) __asm__("FUN_091258a8");
int assign09125e8c(void *dst, const void *src) __asm__("FUN_080641d0");
int req09125e8c(CHBProxy *self, int a, const void *p) __asm__("FUN_09125e8c");

int req09125e8c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x8000000e, ++self->m_16, a);
    char *msg = newMsg09125e8c(self, 18);
    assign09125e8c(msg + 420, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0912666c(CHBProxy *self, int kind) __asm__("FUN_091258a8");
int assign0912666c(void *dst, const void *src) __asm__("FUN_080b1208");
int req0912666c(CHBProxy *self, int a, const void *p) __asm__("FUN_0912666c");

int req0912666c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x8000000c, ++self->m_16, a);
    char *msg = newMsg0912666c(self, 14);
    assign0912666c(msg + 464, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg091a8454(CHBProxy *self, int kind) __asm__("FUN_091a81a8");
int assign091a8454(void *dst, const void *src) __asm__("FUN_080641d0");
int req091a8454(CHBProxy *self, int a, const void *p) __asm__("FUN_091a8454");

int req091a8454(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000006, ++self->m_16, a);
    char *msg = newMsg091a8454(self, 6);
    assign091a8454(msg + 80, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg091a8510(CHBProxy *self, int kind) __asm__("FUN_091a81a8");
int req091a8510(CHBProxy *self, int a, const int *p) __asm__("FUN_091a8510");

int req091a8510(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000008, ++self->m_16, a);
    char *msg = newMsg091a8510(self, 8);
    char *body = msg + 56;
    *(int *)(body + 32) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg091a8568(CHBProxy *self, int kind) __asm__("FUN_091a81a8");
int req091a8568(CHBProxy *self, int a, const int *p) __asm__("FUN_091a8568");

int req091a8568(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000009, ++self->m_16, a);
    char *msg = newMsg091a8568(self, 9);
    char *body = msg + 56;
    *(int *)(body + 36) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg087319f8(CHBProxy *self, int kind) __asm__("FUN_087319a4");
int assign087319f8_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
int req087319f8(CHBProxy *self, int a, const void * p1, const int * p2) __asm__("FUN_087319f8");

int req087319f8(CHBProxy *self, int a, const void * p1, const int * p2)
{
    proxyTrack(self, 0x80000006, ++self->m_16, a);
    char *msg = newMsg087319f8(self, 9);
    assign087319f8_80641d0(msg + 56, p1);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p2;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg091259c0(CHBProxy *self, int kind) __asm__("FUN_091258a8");
int assign091259c0_85be3e0(void *dst, const void *src) __asm__("FUN_085be3e0");
int req091259c0(CHBProxy *self, int a, const void * p1, int p2) __asm__("FUN_091259c0");

int req091259c0(CHBProxy *self, int a, const void * p1, int p2)
{
    proxyTrack(self, 0x80000003, ++self->m_16, a);
    char *msg = newMsg091259c0(self, 3);
    assign091259c0_85be3e0(msg + 56, p1);
    char *body0 = msg + 56;
    *(int *)(body0 + 344) = p2;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}
