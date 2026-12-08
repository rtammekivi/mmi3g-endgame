/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing  -fno-rerun-cse-after-loop */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");

static inline void putB(char *p, const char &v) { *p = v; }
static inline void putW(char *p, const short &v) { *(short *)p = v; }

char *newMsg087120e0(CHBProxy *self, int kind) __asm__("FUN_08711134");
void send087120e0(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_087120e0");

void send087120e0(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg087120e0(self, 64);
    char *body0 = msg + 56;
    *(int *)(body0 + 832) = *p1;
    *(int *)(body0 + 1320) = *p2;
    proxySend(self, msg);
}
