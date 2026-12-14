/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

struct L090670c0 {
    int m_0;
    int m_4;
    char *m_8;
    int m_12;
};
int io1_090670c0(int s, int *n) __asm__("FUN_0806232e");
void io2_090670c0(int s, void *p) __asm__("FUN_09061970");
int f090670c0(L090670c0 *self, int s) __asm__("FUN_090670c0");
int f090670c0(L090670c0 *self, int s)
{
    int n = self->m_0;
    io2_090670c0(io1_090670c0(s, &n), &self->m_12);
    for (int i = 0; i < self->m_0; i++)
        io2_090670c0(s, self->m_8 + i * 136);
    return s;
}


struct L0906c2dc {
    int m_0;
    int m_4;
    char *m_8;
    int m_12;
};
int io1_0906c2dc(int s, int *n) __asm__("FUN_0806232e");
void io2_0906c2dc(int s, void *p) __asm__("FUN_09050e24");
int f0906c2dc(L0906c2dc *self, int s) __asm__("FUN_0906c2dc");
int f0906c2dc(L0906c2dc *self, int s)
{
    int n = self->m_0;
    io2_0906c2dc(io1_0906c2dc(s, &n), &self->m_12);
    for (int i = 0; i < self->m_0; i++)
        io2_0906c2dc(s, self->m_8 + i * 184);
    return s;
}


struct L091272d0 {
    int m_0;
    int m_4;
    char *m_8;
    int m_12;
};
int io1_091272d0(int s, int *n) __asm__("FUN_0806232e");
void io2_091272d0(int s, void *p) __asm__("FUN_085be62c");
int f091272d0(L091272d0 *self, int s) __asm__("FUN_091272d0");
int f091272d0(L091272d0 *self, int s)
{
    int n = self->m_0;
    io2_091272d0(io1_091272d0(s, &n), &self->m_12);
    for (int i = 0; i < self->m_0; i++)
        io2_091272d0(s, self->m_8 + i * 336);
    return s;
}


struct L09067314 {
    int m_0;
    int m_4;
    char *m_8;
    int m_12;
};
int io1_09067314(int s, int *n) __asm__("FUN_08062310");
void io2_09067314(int s, void *p) __asm__("FUN_09061910");
void res_09067314(L09067314 *self, int n) __asm__("FUN_09067240");
int f09067314(L09067314 *self, int s) __asm__("FUN_09067314");
int f09067314(L09067314 *self, int s)
{
    int n = 0;
    io2_09067314(io1_09067314(s, &n), &self->m_12);
    res_09067314(self, n);
    for (int i = 0; i < n; i++)
        io2_09067314(s, self->m_8 + i * 136);
    self->m_0 = n;
    return s;
}


struct L0906c528 {
    int m_0;
    int m_4;
    char *m_8;
    int m_12;
};
int io1_0906c528(int s, int *n) __asm__("FUN_08062310");
void io2_0906c528(int s, void *p) __asm__("FUN_0905119c");
void res_0906c528(L0906c528 *self, int n) __asm__("FUN_0906c454");
int f0906c528(L0906c528 *self, int s) __asm__("FUN_0906c528");
int f0906c528(L0906c528 *self, int s)
{
    int n = 0;
    io2_0906c528(io1_0906c528(s, &n), &self->m_12);
    res_0906c528(self, n);
    for (int i = 0; i < n; i++)
        io2_0906c528(s, self->m_8 + i * 184);
    self->m_0 = n;
    return s;
}


struct L091273ac {
    int m_0;
    int m_4;
    char *m_8;
    int m_12;
};
int io1_091273ac(int s, int *n) __asm__("FUN_08062310");
void io2_091273ac(int s, void *p) __asm__("FUN_085bebe4");
void res_091273ac(L091273ac *self, int n) __asm__("FUN_088805d8");
int f091273ac(L091273ac *self, int s) __asm__("FUN_091273ac");
int f091273ac(L091273ac *self, int s)
{
    int n = 0;
    io2_091273ac(io1_091273ac(s, &n), &self->m_12);
    res_091273ac(self, n);
    for (int i = 0; i < n; i++)
        io2_091273ac(s, self->m_8 + i * 336);
    self->m_0 = n;
    return s;
}


struct L0913c8f0 {
    int m_0;
    int m_4;
    int *m_8;
    int m_12;
};
int io1_0913c8f0(int s, int *n) __asm__("FUN_08062310");
void io2_0913c8f0(int s, void *p) __asm__("FUN_0913c5c0");
void res_0913c8f0(L0913c8f0 *self, int n) __asm__("FUN_0880eec0");
int f0913c8f0(L0913c8f0 *self, int s) __asm__("FUN_0913c8f0");
int f0913c8f0(L0913c8f0 *self, int s)
{
    int n = 0;
    io2_0913c8f0(io1_0913c8f0(s, &n), &self->m_12);
    res_0913c8f0(self, n);
    for (int i = 0; i < n; i++)
        io2_0913c8f0(s, self->m_8 + i);
    self->m_0 = n;
    return s;
}


