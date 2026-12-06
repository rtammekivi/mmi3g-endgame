/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing  -fno-rerun-cse-after-loop */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");

static inline void putB(char *p, const char &v) { *p = v; }
static inline void putW(char *p, const short &v) { *(short *)p = v; }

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
