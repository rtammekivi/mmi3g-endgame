/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");

static inline void putB(char *p, const char &v) { *p = v; }
static inline void putW(char *p, const short &v) { *(short *)p = v; }

char *newMsg0808a128(CHBProxy *self, int kind) __asm__("FUN_0808a0d4");
int assign0808a128_8063558(void *dst, const void *src) __asm__("FUN_08063558");
void send0808a128(CHBProxy *self, const void * p1, int p2) __asm__("FUN_0808a128");

void send0808a128(CHBProxy *self, const void * p1, int p2)
{
    char *msg = newMsg0808a128(self, 0);
    assign0808a128_8063558(msg + 56, p1);
    char *body0 = msg + 56;
    *(int *)(body0 + 32) = p2;
    proxySend(self, msg);
}

char *newMsg0853fdec(CHBProxy *self, int kind) __asm__("FUN_0853fd38");
int assign0853fdec_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send0853fdec(CHBProxy *self, int p1, const void * p2) __asm__("FUN_0853fdec");

void send0853fdec(CHBProxy *self, int p1, const void * p2)
{
    char *msg = newMsg0853fdec(self, 1);
    char *body0 = msg + 56;
    *(int *)(body0 + 32) = p1;
    assign0853fdec_80641d0(msg + 92, p2);
    proxySend(self, msg);
}

char *newMsg0853fe3c(CHBProxy *self, int kind) __asm__("FUN_0853fd38");
int assign0853fe3c_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send0853fe3c(CHBProxy *self, int p1, const void * p2) __asm__("FUN_0853fe3c");

void send0853fe3c(CHBProxy *self, int p1, const void * p2)
{
    char *msg = newMsg0853fe3c(self, 2);
    char *body0 = msg + 56;
    *(int *)(body0 + 32) = p1;
    assign0853fe3c_80641d0(msg + 92, p2);
    proxySend(self, msg);
}

char *newMsg085f569c(CHBProxy *self, int kind) __asm__("FUN_085f54d0");
int assign085f569c_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send085f569c(CHBProxy *self, int p1, const void * p2) __asm__("FUN_085f569c");

void send085f569c(CHBProxy *self, int p1, const void * p2)
{
    char *msg = newMsg085f569c(self, 6);
    char *body0 = msg + 56;
    *(int *)(body0 + 36) = p1;
    assign085f569c_80641d0(msg + 116, p2);
    proxySend(self, msg);
}

char *newMsg08608478(CHBProxy *self, int kind) __asm__("FUN_08608380");
int assign08608478_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send08608478(CHBProxy *self, const void * p1, int p2) __asm__("FUN_08608478");

void send08608478(CHBProxy *self, const void * p1, int p2)
{
    char *msg = newMsg08608478(self, 2);
    assign08608478_80641d0(msg + 56, p1);
    char *body0 = msg + 56;
    *(int *)(body0 + 48) = p2;
    proxySend(self, msg);
}

char *newMsg086084cc(CHBProxy *self, int kind) __asm__("FUN_08608380");
int assign086084cc_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send086084cc(CHBProxy *self, const void * p1, int p2) __asm__("FUN_086084cc");

void send086084cc(CHBProxy *self, const void * p1, int p2)
{
    char *msg = newMsg086084cc(self, 3);
    assign086084cc_80641d0(msg + 56, p1);
    char *body0 = msg + 56;
    *(int *)(body0 + 48) = p2;
    proxySend(self, msg);
}

char *newMsg087069c0(CHBProxy *self, int kind) __asm__("FUN_08706970");
int assign087069c0_807d6b4(void *dst, const void *src) __asm__("FUN_0807d6b4");
void send087069c0(CHBProxy *self, int p1, const void * p2) __asm__("FUN_087069c0");

void send087069c0(CHBProxy *self, int p1, const void * p2)
{
    char *msg = newMsg087069c0(self, 0);
    *(int *)(msg + 56) = p1;
    assign087069c0_807d6b4(msg + 60, p2);
    proxySend(self, msg);
}

char *newMsg08d22e5c(CHBProxy *self, int kind) __asm__("FUN_08d22dd8");
void send08d22e5c(CHBProxy *self, int p1, int p2) __asm__("FUN_08d22e5c");

void send08d22e5c(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg08d22e5c(self, 1);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = p1;
    *(int *)(body0 + 8) = p2;
    proxySend(self, msg);
}

char *newMsg08d24704(CHBProxy *self, int kind) __asm__("FUN_08d24660");
void send08d24704(CHBProxy *self, int p1, int p2) __asm__("FUN_08d24704");

void send08d24704(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg08d24704(self, 1);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = p1;
    *(int *)(body0 + 8) = p2;
    proxySend(self, msg);
}

char *newMsg08d25cc8(CHBProxy *self, int kind) __asm__("FUN_08d25c74");
void send08d25cc8(CHBProxy *self, int p1, int p2) __asm__("FUN_08d25cc8");

void send08d25cc8(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg08d25cc8(self, 1);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = p1;
    *(int *)(body0 + 8) = p2;
    proxySend(self, msg);
}

char *newMsg08f645d0(CHBProxy *self, int kind) __asm__("FUN_08f6401c");
void send08f645d0(CHBProxy *self, int p1, int p2) __asm__("FUN_08f645d0");

void send08f645d0(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg08f645d0(self, 17);
    char *body0 = msg + 120;
    *(int *)(body0 + 48) = p1;
    *(int *)(body0 + 12) = p2;
    proxySend(self, msg);
}

char *newMsg08f64610(CHBProxy *self, int kind) __asm__("FUN_08f6401c");
void send08f64610(CHBProxy *self, int p1, int p2) __asm__("FUN_08f64610");

void send08f64610(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg08f64610(self, 16);
    char *body0 = msg + 120;
    *(int *)(body0 + 52) = p1;
    *(int *)(body0 + 12) = p2;
    proxySend(self, msg);
}

char *newMsg08f64728(CHBProxy *self, int kind) __asm__("FUN_08f6401c");
int assign08f64728_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send08f64728(CHBProxy *self, const void * p1, int p2) __asm__("FUN_08f64728");

void send08f64728(CHBProxy *self, const void * p1, int p2)
{
    char *msg = newMsg08f64728(self, 23);
    assign08f64728_80641d0(msg + 56, p1);
    char *body0 = msg + 120;
    *(int *)(body0 + 12) = p2;
    proxySend(self, msg);
}

char *newMsg08f647b8(CHBProxy *self, int kind) __asm__("FUN_08f6401c");
int assign08f647b8_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send08f647b8(CHBProxy *self, const void * p1, int p2) __asm__("FUN_08f647b8");

void send08f647b8(CHBProxy *self, const void * p1, int p2)
{
    char *msg = newMsg08f647b8(self, 5);
    assign08f647b8_80641d0(msg + 92, p1);
    char *body0 = msg + 120;
    *(int *)(body0 + 12) = p2;
    proxySend(self, msg);
}

char *newMsg08f64808(CHBProxy *self, int kind) __asm__("FUN_08f6401c");
int assign08f64808_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send08f64808(CHBProxy *self, const void * p1, int p2) __asm__("FUN_08f64808");

void send08f64808(CHBProxy *self, const void * p1, int p2)
{
    char *msg = newMsg08f64808(self, 6);
    assign08f64808_80641d0(msg + 56, p1);
    char *body0 = msg + 120;
    *(int *)(body0 + 12) = p2;
    proxySend(self, msg);
}

char *newMsg08f6a4d8(CHBProxy *self, int kind) __asm__("FUN_08f6a238");
int assign08f6a4d8_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send08f6a4d8(CHBProxy *self, int p1, const void * p2) __asm__("FUN_08f6a4d8");

void send08f6a4d8(CHBProxy *self, int p1, const void * p2)
{
    char *msg = newMsg08f6a4d8(self, 0);
    char *body0 = msg + 56;
    *(int *)(body0 + 24) = p1;
    assign08f6a4d8_80641d0(msg + 72, p2);
    proxySend(self, msg);
}

char *newMsg09142d14(CHBProxy *self, int kind) __asm__("FUN_09142c68");
void send09142d14(CHBProxy *self, const int * p1, int p2) __asm__("FUN_09142d14");

void send09142d14(CHBProxy *self, const int * p1, int p2)
{
    char *msg = newMsg09142d14(self, 2);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = p2;
    proxySend(self, msg);
}

char *newMsg0917b654(CHBProxy *self, int kind) __asm__("FUN_0917b488");
int assign0917b654_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send0917b654(CHBProxy *self, int p1, const void * p2) __asm__("FUN_0917b654");

void send0917b654(CHBProxy *self, int p1, const void * p2)
{
    char *msg = newMsg0917b654(self, 6);
    char *body0 = msg + 56;
    *(int *)(body0 + 36) = p1;
    assign0917b654_80641d0(msg + 116, p2);
    proxySend(self, msg);
}

char *newMsg0918d7c0(CHBProxy *self, int kind) __asm__("FUN_0918d6e4");
int assign0918d7c0_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send0918d7c0(CHBProxy *self, int p1, int p2, const void * p3) __asm__("FUN_0918d7c0");

void send0918d7c0(CHBProxy *self, int p1, int p2, const void * p3)
{
    char *msg = newMsg0918d7c0(self, 2);
    char *body0 = msg + 56;
    *(int *)(body0 + 32) = p1;
    *(int *)(body0 + 36) = p2;
    assign0918d7c0_80641d0(msg + 96, p3);
    proxySend(self, msg);
}
