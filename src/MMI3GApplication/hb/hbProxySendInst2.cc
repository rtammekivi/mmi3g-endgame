/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing  -fno-rerun-cse-after-loop */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");

static inline void putB(char *p, const char &v) { *p = v; }
static inline void putW(char *p, const short &v) { *(short *)p = v; }

char *newMsg080d1aac(CHBProxy *self, int kind) __asm__("FUN_080d19f0");
void send080d1aac(CHBProxy *self, const int * p1) __asm__("FUN_080d1aac");

void send080d1aac(CHBProxy *self, const int * p1)
{
    char *msg = newMsg080d1aac(self, 1);
    char *body0 = msg + 56;
    *(int *)(body0 + 16) = *p1;
    proxySend(self, msg);
}

char *newMsg080d1ae4(CHBProxy *self, int kind) __asm__("FUN_080d19f0");
int assign080d1ae4_80bbd40(void *dst, const void *src) __asm__("FUN_080bbd40");
void send080d1ae4(CHBProxy *self, const int * p1, const void * p2) __asm__("FUN_080d1ae4");

void send080d1ae4(CHBProxy *self, const int * p1, const void * p2)
{
    char *msg = newMsg080d1ae4(self, 2);
    char *body0 = msg + 56;
    *(int *)(body0 + 16) = *p1;
    assign080d1ae4_80bbd40(msg + 76, p2);
    proxySend(self, msg);
}

char *newMsg080d1b8c(CHBProxy *self, int kind) __asm__("FUN_080d19f0");
void send080d1b8c(CHBProxy *self, const int * p1) __asm__("FUN_080d1b8c");

void send080d1b8c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg080d1b8c(self, 4);
    char *body0 = msg + 56;
    *(int *)(body0 + 16) = *p1;
    proxySend(self, msg);
}

char *newMsg08105d9c(CHBProxy *self, int kind) __asm__("FUN_08105c90");
int assign08105d9c_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send08105d9c(CHBProxy *self, const void * p1, short p2) __asm__("FUN_08105d9c");

void send08105d9c(CHBProxy *self, const void * p1, short p2)
{
    char *msg = newMsg08105d9c(self, 62);
    assign08105d9c_80641d0(msg + 64, p1);
    char *body0 = msg + 68;
    putW(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg081cc3bc(CHBProxy *self, int kind) __asm__("FUN_081cc294");
void send081cc3bc(CHBProxy *self, char p1) __asm__("FUN_081cc3bc");

void send081cc3bc(CHBProxy *self, char p1)
{
    char *msg = newMsg081cc3bc(self, 3);
    char *body0 = msg + 80;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg081cc3f4(CHBProxy *self, int kind) __asm__("FUN_081cc294");
void send081cc3f4(CHBProxy *self, char p1) __asm__("FUN_081cc3f4");

void send081cc3f4(CHBProxy *self, char p1)
{
    char *msg = newMsg081cc3f4(self, 4);
    char *body0 = msg + 81;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg081ce684(CHBProxy *self, int kind) __asm__("FUN_081ce594");
void send081ce684(CHBProxy *self, char p1) __asm__("FUN_081ce684");

void send081ce684(CHBProxy *self, char p1)
{
    char *msg = newMsg081ce684(self, 2);
    char *body0 = msg + 76;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg0838dd40(CHBProxy *self, int kind) __asm__("FUN_0838dc00");
void send0838dd40(CHBProxy *self, const int * p1, const int * p2, const int * p3) __asm__("FUN_0838dd40");

void send0838dd40(CHBProxy *self, const int * p1, const int * p2, const int * p3)
{
    char *msg = newMsg0838dd40(self, 4);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p2;
    *(int *)(body0 + 8) = *p3;
    proxySend(self, msg);
}

char *newMsg083908ec(CHBProxy *self, int kind) __asm__("FUN_0839089c");
int assign083908ec_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send083908ec(CHBProxy *self, const void * p1, const int * p2, const int * p3) __asm__("FUN_083908ec");

void send083908ec(CHBProxy *self, const void * p1, const int * p2, const int * p3)
{
    char *msg = newMsg083908ec(self, 24);
    assign083908ec_80641d0(msg + 56, p1);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p2;
    *(int *)(body0 + 8) = *p3;
    proxySend(self, msg);
}

char *newMsg08390ab4(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send08390ab4(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_08390ab4");

void send08390ab4(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg08390ab4(self, 2);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = *p2;
    proxySend(self, msg);
}

char *newMsg08390af4(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send08390af4(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_08390af4");

void send08390af4(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg08390af4(self, 3);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = *p2;
    proxySend(self, msg);
}

char *newMsg08390b34(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send08390b34(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_08390b34");

void send08390b34(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg08390b34(self, 4);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = *p2;
    proxySend(self, msg);
}

char *newMsg08390b74(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send08390b74(CHBProxy *self, const int * p1) __asm__("FUN_08390b74");

void send08390b74(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08390b74(self, 23);
    char *body0 = msg + 56;
    *(int *)(body0 + 16) = *p1;
    proxySend(self, msg);
}

char *newMsg08390bac(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send08390bac(CHBProxy *self, const int * p1, const int * p2, char p3) __asm__("FUN_08390bac");

void send08390bac(CHBProxy *self, const int * p1, const int * p2, char p3)
{
    char *msg = newMsg08390bac(self, 26);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = *p2;
    char *body1 = msg + 76;
    putB(body1 + 0, p3);
    proxySend(self, msg);
}

char *newMsg08390bfc(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send08390bfc(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_08390bfc");

void send08390bfc(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg08390bfc(self, 5);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = *p2;
    proxySend(self, msg);
}

char *newMsg08390cec(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send08390cec(CHBProxy *self, const int * p1, const int * p2, char p3) __asm__("FUN_08390cec");

void send08390cec(CHBProxy *self, const int * p1, const int * p2, char p3)
{
    char *msg = newMsg08390cec(self, 27);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = *p2;
    char *body1 = msg + 84;
    putB(body1 + 0, p3);
    proxySend(self, msg);
}

char *newMsg08390d3c(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send08390d3c(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_08390d3c");

void send08390d3c(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg08390d3c(self, 8);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = *p2;
    proxySend(self, msg);
}

char *newMsg08390d7c(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send08390d7c(CHBProxy *self, const int * p1, const int * p2, char p3) __asm__("FUN_08390d7c");

void send08390d7c(CHBProxy *self, const int * p1, const int * p2, char p3)
{
    char *msg = newMsg08390d7c(self, 6);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = *p2;
    char *body1 = msg + 77;
    putB(body1 + 0, p3);
    proxySend(self, msg);
}

char *newMsg08390dcc(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send08390dcc(CHBProxy *self, const int * p1, const int * p2, char p3) __asm__("FUN_08390dcc");

void send08390dcc(CHBProxy *self, const int * p1, const int * p2, char p3)
{
    char *msg = newMsg08390dcc(self, 7);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = *p2;
    char *body1 = msg + 77;
    putB(body1 + 0, p3);
    proxySend(self, msg);
}

char *newMsg08390e1c(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send08390e1c(CHBProxy *self, const int * p1, const int * p2, char p3) __asm__("FUN_08390e1c");

void send08390e1c(CHBProxy *self, const int * p1, const int * p2, char p3)
{
    char *msg = newMsg08390e1c(self, 28);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = *p2;
    char *body1 = msg + 84;
    putB(body1 + 0, p3);
    proxySend(self, msg);
}

char *newMsg08390e6c(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send08390e6c(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_08390e6c");

void send08390e6c(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg08390e6c(self, 11);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = *p2;
    proxySend(self, msg);
}

char *newMsg08390eac(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send08390eac(CHBProxy *self, const int * p1, const int * p2, char p3) __asm__("FUN_08390eac");

void send08390eac(CHBProxy *self, const int * p1, const int * p2, char p3)
{
    char *msg = newMsg08390eac(self, 9);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = *p2;
    char *body1 = msg + 77;
    putB(body1 + 0, p3);
    proxySend(self, msg);
}

char *newMsg08390efc(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send08390efc(CHBProxy *self, const int * p1, const int * p2, char p3) __asm__("FUN_08390efc");

void send08390efc(CHBProxy *self, const int * p1, const int * p2, char p3)
{
    char *msg = newMsg08390efc(self, 10);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = *p2;
    char *body1 = msg + 77;
    putB(body1 + 0, p3);
    proxySend(self, msg);
}

char *newMsg08390f4c(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send08390f4c(CHBProxy *self, const int * p1, const int * p2, char p3) __asm__("FUN_08390f4c");

void send08390f4c(CHBProxy *self, const int * p1, const int * p2, char p3)
{
    char *msg = newMsg08390f4c(self, 29);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = *p2;
    char *body1 = msg + 84;
    putB(body1 + 0, p3);
    proxySend(self, msg);
}

char *newMsg08390f9c(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send08390f9c(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_08390f9c");

void send08390f9c(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg08390f9c(self, 14);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = *p2;
    proxySend(self, msg);
}

char *newMsg08390fdc(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send08390fdc(CHBProxy *self, const int * p1, const int * p2, char p3) __asm__("FUN_08390fdc");

void send08390fdc(CHBProxy *self, const int * p1, const int * p2, char p3)
{
    char *msg = newMsg08390fdc(self, 12);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = *p2;
    char *body1 = msg + 77;
    putB(body1 + 0, p3);
    proxySend(self, msg);
}

char *newMsg0839102c(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send0839102c(CHBProxy *self, const int * p1, const int * p2, char p3) __asm__("FUN_0839102c");

void send0839102c(CHBProxy *self, const int * p1, const int * p2, char p3)
{
    char *msg = newMsg0839102c(self, 13);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = *p2;
    char *body1 = msg + 77;
    putB(body1 + 0, p3);
    proxySend(self, msg);
}

char *newMsg0839107c(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send0839107c(CHBProxy *self, const int * p1, const int * p2, char p3) __asm__("FUN_0839107c");

void send0839107c(CHBProxy *self, const int * p1, const int * p2, char p3)
{
    char *msg = newMsg0839107c(self, 30);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = *p2;
    char *body1 = msg + 84;
    putB(body1 + 0, p3);
    proxySend(self, msg);
}

char *newMsg083910cc(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send083910cc(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_083910cc");

void send083910cc(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg083910cc(self, 17);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = *p2;
    proxySend(self, msg);
}

char *newMsg0839110c(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send0839110c(CHBProxy *self, const int * p1, const int * p2, char p3) __asm__("FUN_0839110c");

void send0839110c(CHBProxy *self, const int * p1, const int * p2, char p3)
{
    char *msg = newMsg0839110c(self, 15);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = *p2;
    char *body1 = msg + 77;
    putB(body1 + 0, p3);
    proxySend(self, msg);
}

char *newMsg0839115c(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send0839115c(CHBProxy *self, const int * p1, const int * p2, char p3) __asm__("FUN_0839115c");

void send0839115c(CHBProxy *self, const int * p1, const int * p2, char p3)
{
    char *msg = newMsg0839115c(self, 16);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = *p2;
    char *body1 = msg + 77;
    putB(body1 + 0, p3);
    proxySend(self, msg);
}

char *newMsg08395498(CHBProxy *self, int kind) __asm__("FUN_083953f0");
void send08395498(CHBProxy *self, const int * p1, const int * p2, const int * p3) __asm__("FUN_08395498");

void send08395498(CHBProxy *self, const int * p1, const int * p2, const int * p3)
{
    char *msg = newMsg08395498(self, 0);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p2;
    *(int *)(body0 + 8) = *p3;
    proxySend(self, msg);
}

char *newMsg083954e4(CHBProxy *self, int kind) __asm__("FUN_083953f0");
void send083954e4(CHBProxy *self, const int * p1, const int * p2, char p3) __asm__("FUN_083954e4");

void send083954e4(CHBProxy *self, const int * p1, const int * p2, char p3)
{
    char *msg = newMsg083954e4(self, 2);
    *(int *)(msg + 56) = *p1;
    *(int *)(msg + 60) = *p2;
    char *body0 = msg + 70;
    putB(body0 + 0, p3);
    proxySend(self, msg);
}

char *newMsg08395530(CHBProxy *self, int kind) __asm__("FUN_083953f0");
void send08395530(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_08395530");

void send08395530(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg08395530(self, 4);
    *(int *)(msg + 56) = *p1;
    *(int *)(msg + 60) = *p2;
    proxySend(self, msg);
}

char *newMsg083955b8(CHBProxy *self, int kind) __asm__("FUN_083953f0");
void send083955b8(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_083955b8");

void send083955b8(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg083955b8(self, 7);
    *(int *)(msg + 56) = *p1;
    *(int *)(msg + 60) = *p2;
    proxySend(self, msg);
}

char *newMsg083955f4(CHBProxy *self, int kind) __asm__("FUN_083953f0");
void send083955f4(CHBProxy *self, const int * p1, const int * p2, const int * p3) __asm__("FUN_083955f4");

void send083955f4(CHBProxy *self, const int * p1, const int * p2, const int * p3)
{
    char *msg = newMsg083955f4(self, 8);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p2;
    *(int *)(body0 + 20) = *p3;
    proxySend(self, msg);
}

char *newMsg08395640(CHBProxy *self, int kind) __asm__("FUN_083953f0");
void send08395640(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_08395640");

void send08395640(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg08395640(self, 9);
    *(int *)(msg + 56) = *p1;
    *(int *)(msg + 60) = *p2;
    proxySend(self, msg);
}

char *newMsg0839567c(CHBProxy *self, int kind) __asm__("FUN_083953f0");
void send0839567c(CHBProxy *self, const int * p1, const int * p2, char p3) __asm__("FUN_0839567c");

void send0839567c(CHBProxy *self, const int * p1, const int * p2, char p3)
{
    char *msg = newMsg0839567c(self, 10);
    *(int *)(msg + 56) = *p1;
    *(int *)(msg + 60) = *p2;
    char *body0 = msg + 80;
    putB(body0 + 0, p3);
    proxySend(self, msg);
}

char *newMsg083956c8(CHBProxy *self, int kind) __asm__("FUN_083953f0");
void send083956c8(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_083956c8");

void send083956c8(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg083956c8(self, 11);
    *(int *)(msg + 56) = *p1;
    *(int *)(msg + 60) = *p2;
    proxySend(self, msg);
}

char *newMsg08395704(CHBProxy *self, int kind) __asm__("FUN_083953f0");
void send08395704(CHBProxy *self, const int * p1, const int * p2, char p3) __asm__("FUN_08395704");

void send08395704(CHBProxy *self, const int * p1, const int * p2, char p3)
{
    char *msg = newMsg08395704(self, 12);
    *(int *)(msg + 56) = *p1;
    *(int *)(msg + 60) = *p2;
    char *body0 = msg + 80;
    putB(body0 + 0, p3);
    proxySend(self, msg);
}

char *newMsg08395750(CHBProxy *self, int kind) __asm__("FUN_083953f0");
void send08395750(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_08395750");

void send08395750(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg08395750(self, 13);
    *(int *)(msg + 56) = *p1;
    *(int *)(msg + 60) = *p2;
    proxySend(self, msg);
}

char *newMsg0839578c(CHBProxy *self, int kind) __asm__("FUN_083953f0");
void send0839578c(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_0839578c");

void send0839578c(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg0839578c(self, 15);
    *(int *)(msg + 56) = *p1;
    *(int *)(msg + 60) = *p2;
    proxySend(self, msg);
}

char *newMsg083957c8(CHBProxy *self, int kind) __asm__("FUN_083953f0");
void send083957c8(CHBProxy *self, const int * p1, const int * p2, short p3) __asm__("FUN_083957c8");

void send083957c8(CHBProxy *self, const int * p1, const int * p2, short p3)
{
    char *msg = newMsg083957c8(self, 14);
    *(int *)(msg + 56) = *p1;
    *(int *)(msg + 60) = *p2;
    char *body0 = msg + 82;
    putW(body0 + 0, p3);
    proxySend(self, msg);
}

char *newMsg0845c158(CHBProxy *self, int kind) __asm__("FUN_0845be3c");
int assign0845c158_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
int assign0845c158_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send0845c158(CHBProxy *self, const void * p1, const void * p2) __asm__("FUN_0845c158");

void send0845c158(CHBProxy *self, const void * p1, const void * p2)
{
    char *msg = newMsg0845c158(self, 8);
    assign0845c158_80641d0(msg + 120, p1);
    assign0845c158_80641d0(msg + 124, p2);
    proxySend(self, msg);
}

char *newMsg0845c23c(CHBProxy *self, int kind) __asm__("FUN_0845be3c");
int assign0845c23c_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send0845c23c(CHBProxy *self, const void * p1, const int * p2) __asm__("FUN_0845c23c");

void send0845c23c(CHBProxy *self, const void * p1, const int * p2)
{
    char *msg = newMsg0845c23c(self, 14);
    assign0845c23c_80641d0(msg + 108, p1);
    char *body0 = msg + 120;
    *(int *)(body0 + 20) = *p2;
    proxySend(self, msg);
}

char *newMsg084661ac(CHBProxy *self, int kind) __asm__("FUN_08465b80");
int assign084661ac_80b1208(void *dst, const void *src) __asm__("FUN_080b1208");
int assign084661ac_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send084661ac(CHBProxy *self, const void * p1, const void * p2) __asm__("FUN_084661ac");

void send084661ac(CHBProxy *self, const void * p1, const void * p2)
{
    char *msg = newMsg084661ac(self, 14);
    assign084661ac_80b1208(msg + 76, p1);
    assign084661ac_80641d0(msg + 92, p2);
    proxySend(self, msg);
}

char *newMsg084783f4(CHBProxy *self, int kind) __asm__("FUN_08478014");
void send084783f4(CHBProxy *self, const int * p1) __asm__("FUN_084783f4");

void send084783f4(CHBProxy *self, const int * p1)
{
    char *msg = newMsg084783f4(self, 19);
    char *body0 = msg + 120;
    *(int *)(body0 + 20) = *p1;
    proxySend(self, msg);
}

char *newMsg085278b8(CHBProxy *self, int kind) __asm__("FUN_08527868");
int assign085278b8_806d09c(void *dst, const void *src) __asm__("FUN_0806d09c");
int assign085278b8_807d6b4(void *dst, const void *src) __asm__("FUN_0807d6b4");
void send085278b8(CHBProxy *self, char p1, const void * p2, const void * p3) __asm__("FUN_085278b8");

void send085278b8(CHBProxy *self, char p1, const void * p2, const void * p3)
{
    char *msg = newMsg085278b8(self, 0);
    char *body0 = msg + 56;
    putB(body0 + 0, p1);
    assign085278b8_806d09c(msg + 58, p2);
    assign085278b8_807d6b4(msg + 64, p3);
    proxySend(self, msg);
}

char *newMsg08527920(CHBProxy *self, int kind) __asm__("FUN_08527868");
int assign08527920_806d09c(void *dst, const void *src) __asm__("FUN_0806d09c");
int assign08527920_807d6b4(void *dst, const void *src) __asm__("FUN_0807d6b4");
void send08527920(CHBProxy *self, char p1, const void * p2, const void * p3) __asm__("FUN_08527920");

void send08527920(CHBProxy *self, char p1, const void * p2, const void * p3)
{
    char *msg = newMsg08527920(self, 1);
    char *body0 = msg + 56;
    putB(body0 + 0, p1);
    assign08527920_806d09c(msg + 58, p2);
    assign08527920_807d6b4(msg + 64, p3);
    proxySend(self, msg);
}

char *newMsg08608af8(CHBProxy *self, int kind) __asm__("FUN_08608380");
int assign08608af8_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
int assign08608af8_80b1208(void *dst, const void *src) __asm__("FUN_080b1208");
int assign08608af8_8608ab8(void *dst, const void *src) __asm__("FUN_08608ab8");
void send08608af8(CHBProxy *self, const void * p1, const void * p2, const void * p3) __asm__("FUN_08608af8");

void send08608af8(CHBProxy *self, const void * p1, const void * p2, const void * p3)
{
    char *msg = newMsg08608af8(self, 1);
    assign08608af8_80641d0(msg + 56, p1);
    assign08608af8_80b1208(msg + 72, p2);
    assign08608af8_8608ab8(msg + 88, p3);
    proxySend(self, msg);
}

char *newMsg08726afc(CHBProxy *self, int kind) __asm__("FUN_08726a68");
int assign08726afc_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send08726afc(CHBProxy *self, const int * p1, const void * p2, const int * p3) __asm__("FUN_08726afc");

void send08726afc(CHBProxy *self, const int * p1, const void * p2, const int * p3)
{
    char *msg = newMsg08726afc(self, 1);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    assign08726afc_80641d0(msg + 64, p2);
    *(int *)(body0 + 12) = *p3;
    proxySend(self, msg);
}

char *newMsg08731c68(CHBProxy *self, int kind) __asm__("FUN_087319a4");
void send08731c68(CHBProxy *self, const int * p1) __asm__("FUN_08731c68");

void send08731c68(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08731c68(self, 1);
    char *body0 = msg + 56;
    *(int *)(body0 + 24) = *p1;
    proxySend(self, msg);
}

char *newMsg08731ca0(CHBProxy *self, int kind) __asm__("FUN_087319a4");
void send08731ca0(CHBProxy *self, const int * p1) __asm__("FUN_08731ca0");

void send08731ca0(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08731ca0(self, 2);
    char *body0 = msg + 56;
    *(int *)(body0 + 28) = *p1;
    proxySend(self, msg);
}

char *newMsg08731f7c(CHBProxy *self, int kind) __asm__("FUN_087319a4");
void send08731f7c(CHBProxy *self, const int * p1, char p2) __asm__("FUN_08731f7c");

void send08731f7c(CHBProxy *self, const int * p1, char p2)
{
    char *msg = newMsg08731f7c(self, 16);
    char *body0 = msg + 56;
    *(int *)(body0 + 56) = *p1;
    char *body1 = msg + 116;
    putB(body1 + 0, p2);
    proxySend(self, msg);
}

char *newMsg08731fc0(CHBProxy *self, int kind) __asm__("FUN_087319a4");
void send08731fc0(CHBProxy *self, const int * p1) __asm__("FUN_08731fc0");

void send08731fc0(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08731fc0(self, 19);
    char *body0 = msg + 120;
    *(int *)(body0 + 56) = *p1;
    proxySend(self, msg);
}

char *newMsg08d2476c(CHBProxy *self, int kind) __asm__("FUN_08d24660");
void send08d2476c(CHBProxy *self, short p1) __asm__("FUN_08d2476c");

void send08d2476c(CHBProxy *self, short p1)
{
    char *msg = newMsg08d2476c(self, 3);
    char *body0 = msg + 68;
    putW(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg08d248e4(CHBProxy *self, int kind) __asm__("FUN_08d24660");
void send08d248e4(CHBProxy *self, const int * p1) __asm__("FUN_08d248e4");

void send08d248e4(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08d248e4(self, 10);
    char *body0 = msg + 56;
    *(int *)(body0 + 52) = *p1;
    proxySend(self, msg);
}

char *newMsg08d25db4(CHBProxy *self, int kind) __asm__("FUN_08d25c74");
void send08d25db4(CHBProxy *self, char p1) __asm__("FUN_08d25db4");

void send08d25db4(CHBProxy *self, char p1)
{
    char *msg = newMsg08d25db4(self, 6);
    char *body0 = msg + 116;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg08d25e3c(CHBProxy *self, int kind) __asm__("FUN_08d25c74");
void send08d25e3c(CHBProxy *self, const int * p1) __asm__("FUN_08d25e3c");

void send08d25e3c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08d25e3c(self, 9);
    char *body0 = msg + 120;
    *(int *)(body0 + 8) = *p1;
    proxySend(self, msg);
}

char *newMsg08d26f94(CHBProxy *self, int kind) __asm__("FUN_08d26e70");
void send08d26f94(CHBProxy *self, char p1) __asm__("FUN_08d26f94");

void send08d26f94(CHBProxy *self, char p1)
{
    char *msg = newMsg08d26f94(self, 10);
    char *body0 = msg + 104;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg08dca8ec(CHBProxy *self, int kind) __asm__("FUN_08dca898");
int assign08dca8ec_8d66448(void *dst, const void *src) __asm__("FUN_08d66448");
int assign08dca8ec_8d66448(void *dst, const void *src) __asm__("FUN_08d66448");
void send08dca8ec(CHBProxy *self, char p1, const void * p2, const void * p3) __asm__("FUN_08dca8ec");

void send08dca8ec(CHBProxy *self, char p1, const void * p2, const void * p3)
{
    char *msg = newMsg08dca8ec(self, 11);
    char *body0 = msg + 56;
    putB(body0 + 0, p1);
    assign08dca8ec_8d66448(msg + 60, p2);
    assign08dca8ec_8d66448(msg + 76, p3);
    proxySend(self, msg);
}

char *newMsg08e4bc70(CHBProxy *self, int kind) __asm__("FUN_08e4bbec");
void send08e4bc70(CHBProxy *self, short p1) __asm__("FUN_08e4bc70");

void send08e4bc70(CHBProxy *self, short p1)
{
    char *msg = newMsg08e4bc70(self, 0);
    char *body0 = msg + 60;
    putW(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg08e4c16c(CHBProxy *self, int kind) __asm__("FUN_08e4bbec");
int assign08e4c16c_8086194(void *dst, const void *src) __asm__("FUN_08086194");
void send08e4c16c(CHBProxy *self, short p1, const void * p2) __asm__("FUN_08e4c16c");

void send08e4c16c(CHBProxy *self, short p1, const void * p2)
{
    char *msg = newMsg08e4c16c(self, 2);
    char *body0 = msg + 62;
    putW(body0 + 0, p1);
    assign08e4c16c_8086194(msg + 80, p2);
    proxySend(self, msg);
}

char *newMsg08e4c1c0(CHBProxy *self, int kind) __asm__("FUN_08e4bbec");
int assign08e4c1c0_8086194(void *dst, const void *src) __asm__("FUN_08086194");
void send08e4c1c0(CHBProxy *self, short p1, const void * p2) __asm__("FUN_08e4c1c0");

void send08e4c1c0(CHBProxy *self, short p1, const void * p2)
{
    char *msg = newMsg08e4c1c0(self, 1);
    char *body0 = msg + 62;
    putW(body0 + 0, p1);
    assign08e4c1c0_8086194(msg + 64, p2);
    proxySend(self, msg);
}

char *newMsg08f5a47c(CHBProxy *self, int kind) __asm__("FUN_08f5a3d4");
int assign08f5a47c_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send08f5a47c(CHBProxy *self, const int * p1, const void * p2) __asm__("FUN_08f5a47c");

void send08f5a47c(CHBProxy *self, const int * p1, const void * p2)
{
    char *msg = newMsg08f5a47c(self, 5);
    char *body0 = msg + 56;
    *(int *)(body0 + 16) = *p1;
    assign08f5a47c_80641d0(msg + 76, p2);
    proxySend(self, msg);
}

char *newMsg08fb2e38(CHBProxy *self, int kind) __asm__("FUN_08fb29ac");
void send08fb2e38(CHBProxy *self, const int * p1) __asm__("FUN_08fb2e38");

void send08fb2e38(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08fb2e38(self, 4);
    char *body0 = msg + 120;
    *(int *)(body0 + 28) = *p1;
    proxySend(self, msg);
}

char *newMsg08fb2eb4(CHBProxy *self, int kind) __asm__("FUN_08fb29ac");
void send08fb2eb4(CHBProxy *self, const int * p1) __asm__("FUN_08fb2eb4");

void send08fb2eb4(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08fb2eb4(self, 6);
    char *body0 = msg + 120;
    *(int *)(body0 + 36) = *p1;
    proxySend(self, msg);
}

char *newMsg08fb2eec(CHBProxy *self, int kind) __asm__("FUN_08fb29ac");
void send08fb2eec(CHBProxy *self, const int * p1) __asm__("FUN_08fb2eec");

void send08fb2eec(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08fb2eec(self, 7);
    char *body0 = msg + 120;
    *(int *)(body0 + 40) = *p1;
    proxySend(self, msg);
}

char *newMsg08fb2f24(CHBProxy *self, int kind) __asm__("FUN_08fb29ac");
void send08fb2f24(CHBProxy *self, const int * p1) __asm__("FUN_08fb2f24");

void send08fb2f24(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08fb2f24(self, 8);
    char *body0 = msg + 120;
    *(int *)(body0 + 44) = *p1;
    proxySend(self, msg);
}

char *newMsg09085098(CHBProxy *self, int kind) __asm__("FUN_09085048");
int assign09085098_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send09085098(CHBProxy *self, char p1, const void * p2) __asm__("FUN_09085098");

void send09085098(CHBProxy *self, char p1, const void * p2)
{
    char *msg = newMsg09085098(self, 7);
    char *body0 = msg + 100;
    putB(body0 + 0, p1);
    assign09085098_80641d0(msg + 104, p2);
    proxySend(self, msg);
}

char *newMsg0913bda8(CHBProxy *self, int kind) __asm__("FUN_0913bd58");
void send0913bda8(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_0913bda8");

void send0913bda8(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg0913bda8(self, 0);
    *(int *)(msg + 56) = *p1;
    *(int *)(msg + 60) = *p2;
    proxySend(self, msg);
}

char *newMsg091407a0(CHBProxy *self, int kind) __asm__("FUN_09140750");
void send091407a0(CHBProxy *self, char p1) __asm__("FUN_091407a0");

void send091407a0(CHBProxy *self, char p1)
{
    char *msg = newMsg091407a0(self, 0);
    char *body0 = msg + 56;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg0919727c(CHBProxy *self, int kind) __asm__("FUN_0919722c");
int assign0919727c_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
int assign0919727c_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
int assign0919727c_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send0919727c(CHBProxy *self, const void * p1, const void * p2, const void * p3) __asm__("FUN_0919727c");

void send0919727c(CHBProxy *self, const void * p1, const void * p2, const void * p3)
{
    char *msg = newMsg0919727c(self, 0);
    assign0919727c_80641d0(msg + 56, p1);
    assign0919727c_80641d0(msg + 60, p2);
    assign0919727c_80641d0(msg + 64, p3);
    proxySend(self, msg);
}

char *newMsg091ad8c4(CHBProxy *self, int kind) __asm__("FUN_091acf04");
int assign091ad8c4_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send091ad8c4(CHBProxy *self, const void * p1, short p2) __asm__("FUN_091ad8c4");

void send091ad8c4(CHBProxy *self, const void * p1, short p2)
{
    char *msg = newMsg091ad8c4(self, 37);
    assign091ad8c4_80641d0(msg + 84, p1);
    char *body0 = msg + 88;
    putW(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091ad918(CHBProxy *self, int kind) __asm__("FUN_091acf04");
int assign091ad918_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send091ad918(CHBProxy *self, const void * p1, short p2) __asm__("FUN_091ad918");

void send091ad918(CHBProxy *self, const void * p1, short p2)
{
    char *msg = newMsg091ad918(self, 38);
    assign091ad918_80641d0(msg + 84, p1);
    char *body0 = msg + 88;
    putW(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091c10a4(CHBProxy *self, int kind) __asm__("FUN_091c0fd4");
void send091c10a4(CHBProxy *self, const int * p1) __asm__("FUN_091c10a4");

void send091c10a4(CHBProxy *self, const int * p1)
{
    char *msg = newMsg091c10a4(self, 2);
    char *body0 = msg + 56;
    *(int *)(body0 + 16) = *p1;
    proxySend(self, msg);
}

char *newMsg091c10dc(CHBProxy *self, int kind) __asm__("FUN_091c0fd4");
void send091c10dc(CHBProxy *self, const int * p1) __asm__("FUN_091c10dc");

void send091c10dc(CHBProxy *self, const int * p1)
{
    char *msg = newMsg091c10dc(self, 3);
    char *body0 = msg + 56;
    *(int *)(body0 + 20) = *p1;
    proxySend(self, msg);
}

char *newMsg091c1114(CHBProxy *self, int kind) __asm__("FUN_091c0fd4");
void send091c1114(CHBProxy *self, const int * p1) __asm__("FUN_091c1114");

void send091c1114(CHBProxy *self, const int * p1)
{
    char *msg = newMsg091c1114(self, 12);
    char *body0 = msg + 56;
    *(int *)(body0 + 24) = *p1;
    proxySend(self, msg);
}

char *newMsg091cfd90(CHBProxy *self, int kind) __asm__("FUN_091cfcfc");
void send091cfd90(CHBProxy *self) __asm__("FUN_091cfd90");

void send091cfd90(CHBProxy *self)
{
    char *msg = newMsg091cfd90(self, 2);
    proxySend(self, msg);
}
