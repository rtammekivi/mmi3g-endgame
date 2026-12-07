/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");
char *newMsg086083d0(CHBProxy *self, int kind) __asm__("FUN_08608380");
int assign086083d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send086083d0(CHBProxy *self, const void *p1, int p2, int p3, int p4) __asm__("FUN_086083d0");

void send086083d0(CHBProxy *self, const void *p1, int p2, int p3, int p4)
{
    char *msg = newMsg086083d0(self, 0);
    assign086083d0(msg + 56, p1);
    char *body0 = msg + 56;
    *(int *)(body0 + 12) = p4;
    *(int *)(body0 + 4) = p2;
    *(int *)(body0 + 8) = p3;
    proxySend(self, msg);
}
