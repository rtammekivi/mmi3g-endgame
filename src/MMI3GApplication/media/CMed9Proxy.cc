/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");

char *newMsg08f64898(CHBProxy *self, int kind) __asm__("FUN_08f6401c");
int assign08f64898(void *dst, const void *src) __asm__("FUN_080641d0");
void send08f64898(CHBProxy *self, const int *a, const int *b, const void *c, int s0, int s1, int s2) __asm__("FUN_08f64898");

void send08f64898(CHBProxy *self, const int *a, const int *b, const void *c, int s0, int s1, int s2)
{
    char *msg = newMsg08f64898(self, 24);
    char *b56 = msg + 56;
    char *body1 = b56 + 124;
    *(int *)(body1 + 16) = *a;
    *(int *)(body1 + 20) = *b;
    assign08f64898(b56 + 0x94, c);
    *(int *)(body1 + 28) = s0;
    *(int *)(body1 + 32) = s1;
    char *body0 = msg + 120;
    *(int *)(body0 + 12) = s2;
    proxySend(self, msg);
}
