/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing  -fno-rerun-cse-after-loop */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");

static inline void putB(char *p, const char &v) { *p = v; }
static inline void putW(char *p, const short &v) { *(short *)p = v; }

char *newMsg09065458(CHBProxy *self, int kind) __asm__("FUN_09065074");
void send09065458(CHBProxy *self, const int * p1, char p2) __asm__("FUN_09065458");

void send09065458(CHBProxy *self, const int * p1, char p2)
{
    char *msg = newMsg09065458(self, 18);
    char *body0 = msg + 56;
    *(int *)(body0 + 284) = *p1;
    putB(body0 + 288, p2);
    proxySend(self, msg);
}
