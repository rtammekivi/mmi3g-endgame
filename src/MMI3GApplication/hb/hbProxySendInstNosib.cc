/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");

static inline void putB(char *p, const char &v) { *p = v; }
static inline void putW(char *p, const short &v) { *(short *)p = v; }

char *newMsg08105f38(CHBProxy *self, int kind) __asm__("FUN_08105c90");
void send08105f38(CHBProxy *self, int p1, int p2) __asm__("FUN_08105f38");

void send08105f38(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg08105f38(self, 2);
    char *body0 = msg + 56;
    *(int *)(body0 + 28) = p1;
    *(int *)(body0 + 32) = p2;
    proxySend(self, msg);
}

char *newMsg0844cd04(CHBProxy *self, int kind) __asm__("FUN_0844ccb4");
void send0844cd04(CHBProxy *self, int p1, int p2) __asm__("FUN_0844cd04");

void send0844cd04(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg0844cd04(self, 0);
    *(int *)(msg + 56) = p1;
    *(int *)(msg + 60) = p2;
    proxySend(self, msg);
}

char *newMsg08459124(CHBProxy *self, int kind) __asm__("FUN_08458f7c");
void send08459124(CHBProxy *self, int p1, int p2) __asm__("FUN_08459124");

void send08459124(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg08459124(self, 7);
    char *body0 = msg + 56;
    *(int *)(body0 + 28) = p1;
    *(int *)(body0 + 32) = p2;
    proxySend(self, msg);
}

char *newMsg0847809c(CHBProxy *self, int kind) __asm__("FUN_08478014");
void send0847809c(CHBProxy *self, int p1, const int * p2) __asm__("FUN_0847809c");

void send0847809c(CHBProxy *self, int p1, const int * p2)
{
    char *msg = newMsg0847809c(self, 1);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = p1;
    *(int *)(body0 + 8) = *p2;
    proxySend(self, msg);
}

char *newMsg08478164(CHBProxy *self, int kind) __asm__("FUN_08478014");
void send08478164(CHBProxy *self, int p1, const int * p2) __asm__("FUN_08478164");

void send08478164(CHBProxy *self, int p1, const int * p2)
{
    char *msg = newMsg08478164(self, 4);
    char *body0 = msg + 56;
    *(int *)(body0 + 16) = p1;
    *(int *)(body0 + 20) = *p2;
    proxySend(self, msg);
}

char *newMsg08478374(CHBProxy *self, int kind) __asm__("FUN_08478014");
void send08478374(CHBProxy *self, int p1, const int * p2) __asm__("FUN_08478374");

void send08478374(CHBProxy *self, int p1, const int * p2)
{
    char *msg = newMsg08478374(self, 16);
    char *body0 = msg + 56;
    *(int *)(body0 + 16) = p1;
    *(int *)(body0 + 20) = *p2;
    proxySend(self, msg);
}

char *newMsg085f5524(CHBProxy *self, int kind) __asm__("FUN_085f54d0");
void send085f5524(CHBProxy *self, int p1, int p2) __asm__("FUN_085f5524");

void send085f5524(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg085f5524(self, 1);
    char *body0 = msg + 56;
    *(int *)(body0 + 32) = p1;
    *(int *)(body0 + 36) = p2;
    proxySend(self, msg);
}

char *newMsg085f5564(CHBProxy *self, int kind) __asm__("FUN_085f54d0");
void send085f5564(CHBProxy *self, const int * p1, int p2, int p3) __asm__("FUN_085f5564");

void send085f5564(CHBProxy *self, const int * p1, int p2, int p3)
{
    char *msg = newMsg085f5564(self, 2);
    char *body0 = msg + 56;
    *(int *)(body0 + 40) = *p1;
    *(int *)(body0 + 36) = p2;
    *(int *)(body0 + 44) = p3;
    proxySend(self, msg);
}

char *newMsg085f57f4(CHBProxy *self, int kind) __asm__("FUN_085f54d0");
void send085f57f4(CHBProxy *self, int p1, int p2) __asm__("FUN_085f57f4");

void send085f57f4(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg085f57f4(self, 9);
    char *body0 = msg + 56;
    *(int *)(body0 + 36) = p1;
    char *body1 = msg + 120;
    *(int *)(body1 + 4) = p2;
    proxySend(self, msg);
}

char *newMsg085f5ae4(CHBProxy *self, int kind) __asm__("FUN_085f54d0");
void send085f5ae4(CHBProxy *self, const int * p1, int p2) __asm__("FUN_085f5ae4");

void send085f5ae4(CHBProxy *self, const int * p1, int p2)
{
    char *msg = newMsg085f5ae4(self, 20);
    char *body0 = msg + 56;
    *(int *)(body0 + 40) = *p1;
    *(int *)(body0 + 36) = p2;
    proxySend(self, msg);
}

char *newMsg087111b0(CHBProxy *self, int kind) __asm__("FUN_08711134");
void send087111b0(CHBProxy *self, int p1, const int * p2) __asm__("FUN_087111b0");

void send087111b0(CHBProxy *self, int p1, const int * p2)
{
    char *msg = newMsg087111b0(self, 18);
    *(int *)(msg + 56) = p1;
    *(int *)(msg + 60) = *p2;
    proxySend(self, msg);
}

char *newMsg087689e4(CHBProxy *self, int kind) __asm__("FUN_08768900");
void send087689e4(CHBProxy *self, int p1, int p2, int p3) __asm__("FUN_087689e4");

void send087689e4(CHBProxy *self, int p1, int p2, int p3)
{
    char *msg = newMsg087689e4(self, 4);
    char *body0 = msg + 56;
    *(int *)(body0 + 12) = p1;
    *(int *)(body0 + 16) = p2;
    *(int *)(body0 + 20) = p3;
    proxySend(self, msg);
}

char *newMsg08d22ec4(CHBProxy *self, int kind) __asm__("FUN_08d22dd8");
void send08d22ec4(CHBProxy *self, int p1, int p2) __asm__("FUN_08d22ec4");

void send08d22ec4(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg08d22ec4(self, 3);
    char *body0 = msg + 56;
    *(int *)(body0 + 12) = p1;
    *(int *)(body0 + 16) = p2;
    proxySend(self, msg);
}

char *newMsg08d247a4(CHBProxy *self, int kind) __asm__("FUN_08d24660");
void send08d247a4(CHBProxy *self, int p1, int p2) __asm__("FUN_08d247a4");

void send08d247a4(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg08d247a4(self, 5);
    char *body0 = msg + 56;
    *(int *)(body0 + 20) = p1;
    *(int *)(body0 + 24) = p2;
    proxySend(self, msg);
}

char *newMsg08d25d74(CHBProxy *self, int kind) __asm__("FUN_08d25c74");
void send08d25d74(CHBProxy *self, int p1, int p2) __asm__("FUN_08d25d74");

void send08d25d74(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg08d25d74(self, 5);
    char *body0 = msg + 56;
    *(int *)(body0 + 52) = p1;
    *(int *)(body0 + 56) = p2;
    proxySend(self, msg);
}

char *newMsg08d26ec4(CHBProxy *self, int kind) __asm__("FUN_08d26e70");
void send08d26ec4(CHBProxy *self, int p1, int p2) __asm__("FUN_08d26ec4");

void send08d26ec4(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg08d26ec4(self, 0);
    *(int *)(msg + 56) = p1;
    *(int *)(msg + 60) = p2;
    proxySend(self, msg);
}

char *newMsg08dd28c4(CHBProxy *self, int kind) __asm__("FUN_08dd2874");
void send08dd28c4(CHBProxy *self, int p1, int p2) __asm__("FUN_08dd28c4");

void send08dd28c4(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg08dd28c4(self, 5);
    *(int *)(msg + 56) = p1;
    *(int *)(msg + 60) = p2;
    proxySend(self, msg);
}

char *newMsg08f6449c(CHBProxy *self, int kind) __asm__("FUN_08f6401c");
void send08f6449c(CHBProxy *self, const int * p1, int p2) __asm__("FUN_08f6449c");

void send08f6449c(CHBProxy *self, const int * p1, int p2)
{
    char *msg = newMsg08f6449c(self, 7);
    char *body0 = msg + 120;
    *(int *)(body0 + 8) = *p1;
    *(int *)(body0 + 12) = p2;
    proxySend(self, msg);
}

char *newMsg08f644dc(CHBProxy *self, int kind) __asm__("FUN_08f6401c");
void send08f644dc(CHBProxy *self, const int * p1, int p2) __asm__("FUN_08f644dc");

void send08f644dc(CHBProxy *self, const int * p1, int p2)
{
    char *msg = newMsg08f644dc(self, 1);
    char *body0 = msg + 120;
    *(int *)(body0 + 16) = *p1;
    *(int *)(body0 + 12) = p2;
    proxySend(self, msg);
}

char *newMsg08f6451c(CHBProxy *self, int kind) __asm__("FUN_08f6401c");
void send08f6451c(CHBProxy *self, const int * p1, int p2) __asm__("FUN_08f6451c");

void send08f6451c(CHBProxy *self, const int * p1, int p2)
{
    char *msg = newMsg08f6451c(self, 2);
    char *body0 = msg + 120;
    *(int *)(body0 + 16) = *p1;
    *(int *)(body0 + 12) = p2;
    proxySend(self, msg);
}

char *newMsg08f64650(CHBProxy *self, int kind) __asm__("FUN_08f6401c");
void send08f64650(CHBProxy *self, const int * p1, int p2) __asm__("FUN_08f64650");

void send08f64650(CHBProxy *self, const int * p1, int p2)
{
    char *msg = newMsg08f64650(self, 9);
    char *body0 = msg + 120;
    *(int *)(body0 + 56) = *p1;
    *(int *)(body0 + 12) = p2;
    proxySend(self, msg);
}

char *newMsg08f64690(CHBProxy *self, int kind) __asm__("FUN_08f6401c");
void send08f64690(CHBProxy *self, const int * p1, int p2) __asm__("FUN_08f64690");

void send08f64690(CHBProxy *self, const int * p1, int p2)
{
    char *msg = newMsg08f64690(self, 4);
    char *body0 = msg + 120;
    *(int *)(body0 + 16) = *p1;
    *(int *)(body0 + 12) = p2;
    proxySend(self, msg);
}

char *newMsg08f64778(CHBProxy *self, int kind) __asm__("FUN_08f6401c");
void send08f64778(CHBProxy *self, const int * p1, int p2) __asm__("FUN_08f64778");

void send08f64778(CHBProxy *self, const int * p1, int p2)
{
    char *msg = newMsg08f64778(self, 3);
    char *body0 = msg + 120;
    *(int *)(body0 + 16) = *p1;
    *(int *)(body0 + 12) = p2;
    proxySend(self, msg);
}

char *newMsg08f64858(CHBProxy *self, int kind) __asm__("FUN_08f6401c");
void send08f64858(CHBProxy *self, int p1, int p2) __asm__("FUN_08f64858");

void send08f64858(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg08f64858(self, 25);
    char *body0 = msg + 120;
    *(int *)(body0 + 52) = p1;
    *(int *)(body0 + 12) = p2;
    proxySend(self, msg);
}

char *newMsg08faf024(CHBProxy *self, int kind) __asm__("FUN_08faef8c");
void send08faf024(CHBProxy *self, const int * p1, int p2) __asm__("FUN_08faf024");

void send08faf024(CHBProxy *self, const int * p1, int p2)
{
    char *msg = newMsg08faf024(self, 2);
    char *body0 = msg + 56;
    *(int *)(body0 + 12) = *p1;
    *(int *)(body0 + 16) = p2;
    proxySend(self, msg);
}

char *newMsg0906d790(CHBProxy *self, int kind) __asm__("FUN_0906d70c");
void send0906d790(CHBProxy *self, int p1, int p2) __asm__("FUN_0906d790");

void send0906d790(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg0906d790(self, 1);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = p1;
    *(int *)(body0 + 8) = p2;
    proxySend(self, msg);
}

char *newMsg0912f5d4(CHBProxy *self, int kind) __asm__("FUN_0912f464");
void send0912f5d4(CHBProxy *self, int p1, int p2, int p3) __asm__("FUN_0912f5d4");

void send0912f5d4(CHBProxy *self, int p1, int p2, int p3)
{
    char *msg = newMsg0912f5d4(self, 6);
    char *body0 = msg + 56;
    *(int *)(body0 + 24) = p1;
    *(int *)(body0 + 28) = p2;
    *(int *)(body0 + 32) = p3;
    proxySend(self, msg);
}

char *newMsg0913e220(CHBProxy *self, int kind) __asm__("FUN_0913e000");
void send0913e220(CHBProxy *self, const int * p1, int p2) __asm__("FUN_0913e220");

void send0913e220(CHBProxy *self, const int * p1, int p2)
{
    char *msg = newMsg0913e220(self, 7);
    char *body0 = msg + 56;
    *(int *)(body0 + 12) = *p1;
    *(int *)(body0 + 8) = p2;
    proxySend(self, msg);
}

char *newMsg091487c4(CHBProxy *self, int kind) __asm__("FUN_091481d4");
int assign091487c4_9144654(void *dst, const void *src) __asm__("FUN_09144654");
void send091487c4(CHBProxy *self, int p1, const void * p2) __asm__("FUN_091487c4");

void send091487c4(CHBProxy *self, int p1, const void * p2)
{
    char *msg = newMsg091487c4(self, 23);
    char *body0 = msg + 56;
    *(int *)(body0 + 48) = p1;
    assign091487c4_9144654(msg + 108, p2);
    proxySend(self, msg);
}

char *newMsg0915e550(CHBProxy *self, int kind) __asm__("FUN_0915e2d8");
void send0915e550(CHBProxy *self, const int * p1, int p2) __asm__("FUN_0915e550");

void send0915e550(CHBProxy *self, const int * p1, int p2)
{
    char *msg = newMsg0915e550(self, 10);
    char *body0 = msg + 56;
    *(int *)(body0 + 24) = *p1;
    *(int *)(body0 + 28) = p2;
    proxySend(self, msg);
}

char *newMsg0915e600(CHBProxy *self, int kind) __asm__("FUN_0915e2d8");
void send0915e600(CHBProxy *self, const int * p1, int p2) __asm__("FUN_0915e600");

void send0915e600(CHBProxy *self, const int * p1, int p2)
{
    char *msg = newMsg0915e600(self, 13);
    char *body0 = msg + 56;
    *(int *)(body0 + 32) = *p1;
    *(int *)(body0 + 28) = p2;
    proxySend(self, msg);
}

char *newMsg0916ecf0(CHBProxy *self, int kind) __asm__("FUN_0916ec6c");
void send0916ecf0(CHBProxy *self, int p1, int p2, int p3) __asm__("FUN_0916ecf0");

void send0916ecf0(CHBProxy *self, int p1, int p2, int p3)
{
    char *msg = newMsg0916ecf0(self, 5);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = p1;
    *(int *)(body0 + 8) = p2;
    *(int *)(body0 + 12) = p3;
    proxySend(self, msg);
}

char *newMsg0916ee68(CHBProxy *self, int kind) __asm__("FUN_0916ec6c");
void send0916ee68(CHBProxy *self, const int * p1, int p2) __asm__("FUN_0916ee68");

void send0916ee68(CHBProxy *self, const int * p1, int p2)
{
    char *msg = newMsg0916ee68(self, 3);
    char *body0 = msg + 56;
    *(int *)(body0 + 32) = *p1;
    *(int *)(body0 + 24) = p2;
    proxySend(self, msg);
}

char *newMsg0917b4dc(CHBProxy *self, int kind) __asm__("FUN_0917b488");
void send0917b4dc(CHBProxy *self, int p1, int p2) __asm__("FUN_0917b4dc");

void send0917b4dc(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg0917b4dc(self, 1);
    char *body0 = msg + 56;
    *(int *)(body0 + 32) = p1;
    *(int *)(body0 + 36) = p2;
    proxySend(self, msg);
}

char *newMsg0917b51c(CHBProxy *self, int kind) __asm__("FUN_0917b488");
void send0917b51c(CHBProxy *self, const int * p1, int p2, int p3) __asm__("FUN_0917b51c");

void send0917b51c(CHBProxy *self, const int * p1, int p2, int p3)
{
    char *msg = newMsg0917b51c(self, 2);
    char *body0 = msg + 56;
    *(int *)(body0 + 40) = *p1;
    *(int *)(body0 + 36) = p2;
    *(int *)(body0 + 44) = p3;
    proxySend(self, msg);
}

char *newMsg0917b7ac(CHBProxy *self, int kind) __asm__("FUN_0917b488");
void send0917b7ac(CHBProxy *self, int p1, int p2) __asm__("FUN_0917b7ac");

void send0917b7ac(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg0917b7ac(self, 9);
    char *body0 = msg + 56;
    *(int *)(body0 + 36) = p1;
    char *body1 = msg + 120;
    *(int *)(body1 + 4) = p2;
    proxySend(self, msg);
}

char *newMsg0917b7ec(CHBProxy *self, int kind) __asm__("FUN_0917b488");
void send0917b7ec(CHBProxy *self, const int * p1, int p2) __asm__("FUN_0917b7ec");

void send0917b7ec(CHBProxy *self, const int * p1, int p2)
{
    char *msg = newMsg0917b7ec(self, 10);
    char *body0 = msg + 56;
    *(int *)(body0 + 40) = *p1;
    char *body1 = msg + 120;
    *(int *)(body1 + 8) = p2;
    proxySend(self, msg);
}

char *newMsg0917b888(CHBProxy *self, int kind) __asm__("FUN_0917b488");
void send0917b888(CHBProxy *self, const int * p1, int p2) __asm__("FUN_0917b888");

void send0917b888(CHBProxy *self, const int * p1, int p2)
{
    char *msg = newMsg0917b888(self, 11);
    char *body0 = msg + 56;
    *(int *)(body0 + 40) = *p1;
    char *body1 = msg + 120;
    *(int *)(body1 + 8) = p2;
    proxySend(self, msg);
}

char *newMsg0917b924(CHBProxy *self, int kind) __asm__("FUN_0917b488");
void send0917b924(CHBProxy *self, const int * p1, int p2) __asm__("FUN_0917b924");

void send0917b924(CHBProxy *self, const int * p1, int p2)
{
    char *msg = newMsg0917b924(self, 12);
    char *body0 = msg + 56;
    *(int *)(body0 + 40) = *p1;
    char *body1 = msg + 120;
    *(int *)(body1 + 8) = p2;
    proxySend(self, msg);
}

char *newMsg0917b9c0(CHBProxy *self, int kind) __asm__("FUN_0917b488");
void send0917b9c0(CHBProxy *self, const int * p1, int p2) __asm__("FUN_0917b9c0");

void send0917b9c0(CHBProxy *self, const int * p1, int p2)
{
    char *msg = newMsg0917b9c0(self, 13);
    char *body0 = msg + 56;
    *(int *)(body0 + 40) = *p1;
    char *body1 = msg + 120;
    *(int *)(body1 + 8) = p2;
    proxySend(self, msg);
}

char *newMsg0917e4e8(CHBProxy *self, int kind) __asm__("FUN_0917e3e4");
void send0917e4e8(CHBProxy *self, int p1, int p2, int p3) __asm__("FUN_0917e4e8");

void send0917e4e8(CHBProxy *self, int p1, int p2, int p3)
{
    char *msg = newMsg0917e4e8(self, 2);
    char *body0 = msg + 56;
    *(int *)(body0 + 12) = p1;
    *(int *)(body0 + 16) = p2;
    *(int *)(body0 + 20) = p3;
    proxySend(self, msg);
}

char *newMsg0917e598(CHBProxy *self, int kind) __asm__("FUN_0917e3e4");
void send0917e598(CHBProxy *self, int p1, int p2) __asm__("FUN_0917e598");

void send0917e598(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg0917e598(self, 4);
    char *body0 = msg + 56;
    *(int *)(body0 + 52) = p1;
    *(int *)(body0 + 56) = p2;
    proxySend(self, msg);
}

char *newMsg091a04c0(CHBProxy *self, int kind) __asm__("FUN_091a0278");
void send091a04c0(CHBProxy *self, int p1, int p2, int p3) __asm__("FUN_091a04c0");

void send091a04c0(CHBProxy *self, int p1, int p2, int p3)
{
    char *msg = newMsg091a04c0(self, 5);
    char *body0 = msg + 56;
    *(int *)(body0 + 28) = p1;
    *(int *)(body0 + 32) = p2;
    *(int *)(body0 + 36) = p3;
    proxySend(self, msg);
}

char *newMsg091a3688(CHBProxy *self, int kind) __asm__("FUN_091a3638");
void send091a3688(CHBProxy *self, int p1, int p2, int p3) __asm__("FUN_091a3688");

void send091a3688(CHBProxy *self, int p1, int p2, int p3)
{
    char *msg = newMsg091a3688(self, 2);
    char *body0 = msg + 56;
    *(int *)(body0 + 16) = p1;
    *(int *)(body0 + 20) = p2;
    *(int *)(body0 + 24) = p3;
    proxySend(self, msg);
}

char *newMsg091bacf8(CHBProxy *self, int kind) __asm__("FUN_091bac74");
void send091bacf8(CHBProxy *self, int p1, int p2, int p3) __asm__("FUN_091bacf8");

void send091bacf8(CHBProxy *self, int p1, int p2, int p3)
{
    char *msg = newMsg091bacf8(self, 0);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = p1;
    *(int *)(body0 + 8) = p2;
    *(int *)(body0 + 12) = p3;
    proxySend(self, msg);
}

char *newMsg091c1028(CHBProxy *self, int kind) __asm__("FUN_091c0fd4");
void send091c1028(CHBProxy *self, int p1, const int * p2) __asm__("FUN_091c1028");

void send091c1028(CHBProxy *self, int p1, const int * p2)
{
    char *msg = newMsg091c1028(self, 0);
    *(int *)(msg + 56) = p1;
    *(int *)(msg + 60) = *p2;
    proxySend(self, msg);
}

char *newMsg091c12b0(CHBProxy *self, int kind) __asm__("FUN_091c0fd4");
void send091c12b0(CHBProxy *self, int p1, const int * p2) __asm__("FUN_091c12b0");

void send091c12b0(CHBProxy *self, int p1, const int * p2)
{
    char *msg = newMsg091c12b0(self, 11);
    *(int *)(msg + 56) = p1;
    *(int *)(msg + 60) = *p2;
    proxySend(self, msg);
}
