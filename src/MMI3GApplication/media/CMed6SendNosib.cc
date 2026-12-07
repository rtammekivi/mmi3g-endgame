/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");
char *newMsg08f6a5fc(CHBProxy *self, int kind) __asm__("FUN_08f6a238");
void send08f6a5fc(CHBProxy *self, int p1, const int *p2) __asm__("FUN_08f6a5fc");

void send08f6a5fc(CHBProxy *self, int p1, const int *p2)
{
    char *msg = newMsg08f6a5fc(self, 12);
    char *body0 = msg + 56;
    *(int *)(body0 + 24) = p1;
    *(int *)(body0 + 1000) = *p2;
    proxySend(self, msg);
}
