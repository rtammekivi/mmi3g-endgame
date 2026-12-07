/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");

static inline void putB(char *p, const char &v) { *p = v; }
static inline void putW(char *p, const short &v) { *(short *)p = v; }

char *newMsg09065540(CHBProxy *self, int kind) __asm__("FUN_09065074");
void send09065540(CHBProxy *self, short p1) __asm__("FUN_09065540");

void send09065540(CHBProxy *self, short p1)
{
    char *msg = newMsg09065540(self, 8);
    putW(msg + 0x1cc, p1);
    proxySend(self, msg);
}

char *newMsg090656b8(CHBProxy *self, int kind) __asm__("FUN_09065074");
void send090656b8(CHBProxy *self, char p1) __asm__("FUN_090656b8");

void send090656b8(CHBProxy *self, char p1)
{
    char *msg = newMsg090656b8(self, 11);
    putB(msg + 0x1f4, p1);
    proxySend(self, msg);
}
