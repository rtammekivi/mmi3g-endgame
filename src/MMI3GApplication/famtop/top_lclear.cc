/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
struct PtrList {
    int count;
    void **at(int i) __asm__("FUN_0805f3e4");
    void resize(int n, const int &fill) __asm__("FUN_080774b0");
};
struct S0922b584 {
    int m_0[3];
    int m_12;
    void *m_16;
    PtrList m_list;
};
void f0922b584(S0922b584 *self) __asm__("FUN_0922b584");
void f0922b584(S0922b584 *self)
{
    PtrList *l = &self->m_list;
    for (int i = 0; i < self->m_list.count; i++)
        operator delete(*l->at(i));
    l->resize(0, 0);
    if (self->m_16) {
        operator delete(self->m_16);
        self->m_16 = 0;
    }
    self->m_12 = 0;
}

struct S0922b8a8 {
    int m_0[3];
    int m_12;
    void *m_16;
    PtrList m_list;
};
void f0922b8a8(S0922b8a8 *self) __asm__("FUN_0922b8a8");
void f0922b8a8(S0922b8a8 *self)
{
    PtrList *l = &self->m_list;
    for (int i = 0; i < self->m_list.count; i++)
        operator delete(*l->at(i));
    l->resize(0, 0);
    if (self->m_16) {
        operator delete(self->m_16);
        self->m_16 = 0;
    }
    self->m_12 = 0;
}

struct S0922bd64 {
    int m_0[3];
    int m_12;
    void *m_16;
    PtrList m_list;
};
void f0922bd64(S0922bd64 *self) __asm__("FUN_0922bd64");
void f0922bd64(S0922bd64 *self)
{
    PtrList *l = &self->m_list;
    for (int i = 0; i < self->m_list.count; i++)
        operator delete(*l->at(i));
    l->resize(0, 0);
    if (self->m_16) {
        operator delete(self->m_16);
        self->m_16 = 0;
    }
    self->m_12 = 0;
}

struct S0922c14c {
    int m_0[3];
    int m_12;
    void *m_16;
    PtrList m_list;
};
void f0922c14c(S0922c14c *self) __asm__("FUN_0922c14c");
void f0922c14c(S0922c14c *self)
{
    PtrList *l = &self->m_list;
    for (int i = 0; i < self->m_list.count; i++)
        operator delete(*l->at(i));
    l->resize(0, 0);
    if (self->m_16) {
        operator delete(self->m_16);
        self->m_16 = 0;
    }
    self->m_12 = 0;
}
