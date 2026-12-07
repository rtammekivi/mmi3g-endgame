/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");

static inline void putB(char *p, const char &v) { *p = v; }
static inline void putW(char *p, const short &v) { *(short *)p = v; }

char *newMsg090656f0(CHBProxy *self, int kind) __asm__("FUN_09065074");
void send090656f0(CHBProxy *self, const int * p1, int p2) __asm__("FUN_090656f0");

void send090656f0(CHBProxy *self, const int * p1, int p2)
{
    char *msg = newMsg090656f0(self, 29);
    char *body0 = msg + 56;
    *(int *)(body0 + 448) = *p1;
    *(int *)(body0 + 20) = p2;
    proxySend(self, msg);
}

char *newMsg09065830(CHBProxy *self, int kind) __asm__("FUN_09065074");
void send09065830(CHBProxy *self, int p1, int p2) __asm__("FUN_09065830");

void send09065830(CHBProxy *self, int p1, int p2)
{
    char *msg = newMsg09065830(self, 36);
    char *body0 = msg + 500;
    *(int *)(body0 + 16) = p1;
    *(int *)(body0 + 20) = p2;
    proxySend(self, msg);
}
