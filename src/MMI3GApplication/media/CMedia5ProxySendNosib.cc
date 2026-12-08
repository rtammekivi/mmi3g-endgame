/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");
char *newMsg08f6a390(CHBProxy *self, int kind) __asm__("FUN_08f6a238");

void send08f6a390(CHBProxy *self, int p1, int p2) __asm__("FUN_08f6a390");
void send08f6a390(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg08f6a390(self, 21);
    char *body0 = msg + 56;
    *(int *)(body0 + 24) = p1;
    *(int *)(body0 + 64) = p2;
    proxySend(self, msg);
}

void send08f6a3d0(CHBProxy *self, int p1, int p2) __asm__("FUN_08f6a3d0");
void send08f6a3d0(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg08f6a390(self, 22);
    char *body0 = msg + 56;
    *(int *)(body0 + 24) = p1;
    *(int *)(body0 + 64) = p2;
    proxySend(self, msg);
}

char *newMsg08f6a238(CHBProxy *self, int kind) __asm__("FUN_08f6a238");

void send08f6a6dc(CHBProxy *self, int a, int b, int c) __asm__("FUN_08f6a6dc");
void send08f6a6dc(CHBProxy *self, int a, int b, int c)
{
    char *msg = newMsg08f6a238(self, 9);
    char *body0 = msg + 56;
    *(int *)(body0 + 24) = a;
    int *body1 = (int *)(body0 + 956);
    body1[12] = b;
    body1[13] = c;
    proxySend(self, msg);
}

void send08f6a728(CHBProxy *self, int a, const int *b, int c) __asm__("FUN_08f6a728");
void send08f6a728(CHBProxy *self, int a, const int *b, int c)
{
    char *msg = newMsg08f6a238(self, 36);
    char *body0 = msg + 56;
    *(int *)(body0 + 24) = a;
    int *body1 = (int *)(body0 + 1020);
    body1[2] = *b;
    body1[3] = c;
    proxySend(self, msg);
}

void send08f6a7b0(CHBProxy *self, int a, int b, int c) __asm__("FUN_08f6a7b0");
void send08f6a7b0(CHBProxy *self, int a, int b, int c)
{
    char *msg = newMsg08f6a238(self, 17);
    char *body0 = msg + 56;
    *(int *)(body0 + 24) = a;
    int *body1 = (int *)(body0 + 1020);
    body1[4] = b;
    body1[5] = c;
    proxySend(self, msg);
}
