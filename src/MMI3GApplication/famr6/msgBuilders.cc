/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
char *msgCreate(char *, int) __asm__("FUN_08d2aea4");
void msgSend(char *, char *) __asm__("FUN_08093164");
template <class T> inline void msgPut(char *p, const T &v) { *(T *)p = v; }

void msg08d2af2c(char *self, float a) __asm__("FUN_08d2af2c");
void msg08d2af2c(char *self, float a)
{
    char *m = msgCreate(self, 1);
    *(float *)(m + 60) = a;
    msgSend(self, m);
}

void msg08d2b524(char *self, short a, int c) __asm__("FUN_08d2b524");
void msg08d2b524(char *self, short a, int c)
{
    char *m = msgCreate(self, 23);
    char *d = m + 56;
    msgPut(d + 0xd0, a);
    *(int *)(d + 56) = c;
    msgSend(self, m);
}

void msg08d2b6e8(char *self, const int *a, int c) __asm__("FUN_08d2b6e8");
void msg08d2b6e8(char *self, const int *a, int c)
{
    char *m = msgCreate(self, 32);
    int *q = (int *)(m + 0x134);
    q[10] = *a;
    q[11] = c;
    msgSend(self, m);
}

void msg08d2b72c(char *self, int a, int b, int c) __asm__("FUN_08d2b72c");
void msg08d2b72c(char *self, int a, int b, int c)
{
    char *m = msgCreate(self, 33);
    int *q = (int *)(m + 0x134);
    q[12] = a;
    q[13] = b;
    q[14] = c;
    msgSend(self, m);
}

void msg08d2b84c(char *self, const int *a, int b, int c) __asm__("FUN_08d2b84c");
void msg08d2b84c(char *self, const int *a, int b, int c)
{
    char *m = msgCreate(self, 36);
    int *q = (int *)(m + 0x174);
    q[12] = *a;
    q[13] = b;
    q[14] = c;
    msgSend(self, m);
}

void msg08d2bad4(char *self, const int *a, int c) __asm__("FUN_08d2bad4");
void msg08d2bad4(char *self, const int *a, int c)
{
    char *m = msgCreate(self, 49);
    int *q = (int *)(m + 0x2f4);
    q[9] = *a;
    q[4] = c;
    msgSend(self, m);
}

void msg08d2bbd8(char *self, short a) __asm__("FUN_08d2bbd8");
void msg08d2bbd8(char *self, short a)
{
    char *m = msgCreate(self, 54);
    msgPut(m + 0x33c, a);
    msgSend(self, m);
}
