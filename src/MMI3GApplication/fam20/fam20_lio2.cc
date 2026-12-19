/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
/* asmtree-syms:          _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct L080ed0d4 {
    int m_0;
    int m_4;
    char *m_8;
    int m_12;
};
int io1_080ed0d4(int s, int *n) __asm__("FUN_08062310");
void io2_080ed0d4(int s, void *p) __asm__("FUN_080f528c");
void res_080ed0d4(L080ed0d4 *self, int n) __asm__("FUN_080ed000");
int f080ed0d4(L080ed0d4 *self, int s) __asm__("FUN_080ed0d4");
int f080ed0d4(L080ed0d4 *self, int s)
{
    int n = 0;
    io2_080ed0d4(io1_080ed0d4(s, &n), &self->m_12);
    res_080ed0d4(self, n);
    for (int i = 0; i < n; i++)
        io2_080ed0d4(s, self->m_8 + i * 184);
    self->m_0 = n;
    return s;
}

struct L08109e5c {
    int m_0;
    int m_4;
    char *m_8;
    int m_12;
};
int io1_08109e5c(int s, int *n) __asm__("FUN_08062310");
void io2_08109e5c(int s, void *p) __asm__("FUN_0833bc50");
void res_08109e5c(L08109e5c *self, int n) __asm__("FUN_08109d88");
int f08109e5c(L08109e5c *self, int s) __asm__("FUN_08109e5c");
int f08109e5c(L08109e5c *self, int s)
{
    int n = 0;
    io2_08109e5c(io1_08109e5c(s, &n), &self->m_12);
    res_08109e5c(self, n);
    for (int i = 0; i < n; i++)
        io2_08109e5c(s, self->m_8 + i * 368);
    self->m_0 = n;
    return s;
}

struct L0810ebe8 {
    int m_0;
    int m_4;
    char *m_8;
    int m_12;
};
int io1_0810ebe8(int s, int *n) __asm__("FUN_08062310");
void io2_0810ebe8(int s, void *p) __asm__("FUN_080f7674");
void res_0810ebe8(L0810ebe8 *self, int n) __asm__("FUN_0810eb14");
int f0810ebe8(L0810ebe8 *self, int s) __asm__("FUN_0810ebe8");
int f0810ebe8(L0810ebe8 *self, int s)
{
    int n = 0;
    io2_0810ebe8(io1_0810ebe8(s, &n), &self->m_12);
    res_0810ebe8(self, n);
    for (int i = 0; i < n; i++)
        io2_0810ebe8(s, self->m_8 + i * 152);
    self->m_0 = n;
    return s;
}

struct L08169640 {
    int m_0;
    int m_4;
    char *m_8;
    int m_12;
};
int io1_08169640(int s, int *n) __asm__("FUN_08062310");
void io2_08169640(int s, void *p) __asm__("FUN_08d6688c");
void res_08169640(L08169640 *self, int n) __asm__("FUN_0811ed10");
int f08169640(L08169640 *self, int s) __asm__("FUN_08169640");
int f08169640(L08169640 *self, int s)
{
    int n = 0;
    io2_08169640(io1_08169640(s, &n), &self->m_12);
    res_08169640(self, n);
    for (int i = 0; i < n; i++)
        io2_08169640(s, self->m_8 + i * 168);
    self->m_0 = n;
    return s;
}

struct L0817a2d4 {
    int m_0;
    int m_4;
    char *m_8;
    int m_12;
};
int io1_0817a2d4(int s, int *n) __asm__("FUN_08062310");
void io2_0817a2d4(int s, void *p) __asm__("FUN_08179734");
void res_0817a2d4(L0817a2d4 *self, int n) __asm__("FUN_0817a200");
int f0817a2d4(L0817a2d4 *self, int s) __asm__("FUN_0817a2d4");
int f0817a2d4(L0817a2d4 *self, int s)
{
    int n = 0;
    io2_0817a2d4(io1_0817a2d4(s, &n), &self->m_12);
    res_0817a2d4(self, n);
    for (int i = 0; i < n; i++)
        io2_0817a2d4(s, self->m_8 + i * 140);
    self->m_0 = n;
    return s;
}

struct L0817a420 {
    int m_0;
    int m_4;
    char *m_8;
    int m_12;
};
int io1_0817a420(int s, int *n) __asm__("FUN_08062310");
void io2_0817a420(int s, void *p) __asm__("FUN_08336260");
void res_0817a420(L0817a420 *self, int n) __asm__("FUN_0817a34c");
int f0817a420(L0817a420 *self, int s) __asm__("FUN_0817a420");
int f0817a420(L0817a420 *self, int s)
{
    int n = 0;
    io2_0817a420(io1_0817a420(s, &n), &self->m_12);
    res_0817a420(self, n);
    for (int i = 0; i < n; i++)
        io2_0817a420(s, self->m_8 + i * 536);
    self->m_0 = n;
    return s;
}

struct L0817e634 {
    int m_0;
    int m_4;
    char *m_8;
    int m_12;
};
int io1_0817e634(int s, int *n) __asm__("FUN_08062310");
void io2_0817e634(int s, void *p) __asm__("FUN_08335234");
void res_0817e634(L0817e634 *self, int n) __asm__("FUN_0817e560");
int f0817e634(L0817e634 *self, int s) __asm__("FUN_0817e634");
int f0817e634(L0817e634 *self, int s)
{
    int n = 0;
    io2_0817e634(io1_0817e634(s, &n), &self->m_12);
    res_0817e634(self, n);
    for (int i = 0; i < n; i++)
        io2_0817e634(s, self->m_8 + i * 252);
    self->m_0 = n;
    return s;
}

struct L085bea2c {
    int m_0;
    int m_4;
    char *m_8;
    int m_12;
};
int io1_085bea2c(int s, int *n) __asm__("FUN_08062310");
void io2_085bea2c(int s, void *p) __asm__("FUN_085bfc64");
void res_085bea2c(L085bea2c *self, int n) __asm__("FUN_085be958");
int f085bea2c(L085bea2c *self, int s) __asm__("FUN_085bea2c");
int f085bea2c(L085bea2c *self, int s)
{
    int n = 0;
    io2_085bea2c(io1_085bea2c(s, &n), &self->m_12);
    res_085bea2c(self, n);
    for (int i = 0; i < n; i++)
        io2_085bea2c(s, self->m_8 + i * 140);
    self->m_0 = n;
    return s;
}

struct L08dab49c {
    int m_0;
    int m_4;
    char *m_8;
    int m_12;
};
int io1_08dab49c(int s, int *n) __asm__("FUN_08062310");
void io2_08dab49c(int s, void *p) __asm__("FUN_0833f22c");
void res_08dab49c(L08dab49c *self, int n) __asm__("FUN_08dab0b8");
int f08dab49c(L08dab49c *self, int s) __asm__("FUN_08dab49c");
int f08dab49c(L08dab49c *self, int s)
{
    int n = 0;
    io2_08dab49c(io1_08dab49c(s, &n), &self->m_12);
    res_08dab49c(self, n);
    for (int i = 0; i < n; i++)
        io2_08dab49c(s, self->m_8 + i * 136);
    self->m_0 = n;
    return s;
}
