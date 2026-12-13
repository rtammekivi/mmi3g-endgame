/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN3LogC1EPv=0x08079758 _ZN3LogD1Ev=0x0807970c */
extern "C" char d_09ce17bc[];
extern char vtbl85d1a3c0[] __asm__("d_0958bdec");
extern char vtbl85d1a3c1[] __asm__("d_0958be90");
extern char vtbl85d1a3c2[] __asm__("d_0958befc");
extern char vtbl85d1a3c3[] __asm__("d_0958bf28");
extern char vt85d101c0[] __asm__("d_0958b924");
extern char vt85d101c1[] __asm__("d_0958ba1c");
extern char vt85d101c2[] __asm__("d_0958bb20");
extern char vt85d101c3[] __asm__("d_0958bbac");

struct Log {
    void *l;
    Log(void *ctx);
    ~Log();
};

struct Raw85d1a3c {
    char *m_vptr;
    int m_4[4];
    char *m_vptr20;
};

void base85d1a3c(Raw85d1a3c *self) __asm__("FUN_08f90cb4");
void baseDtor85d1a3c(Raw85d1a3c *self) __asm__("FUN_08f90bbc");
void delete85d1a3c(void *p) __asm__("FUN_0807e414");
void ctor85d1a3c(Raw85d1a3c *self) __asm__("FUN_085d1a3c");
void m1274(char *p) __asm__("FUN_085d1274");
void m12c0(char *p) __asm__("FUN_085d12c0");
void m156c(char *p) __asm__("FUN_085d156c");
void base85d101c(char *p) __asm__("FUN_08f85688");
void d0_85d10bc(char *self) __asm__("FUN_085d10bc");
void dtor0_85d1b28(Raw85d1a3c *self) __asm__("FUN_085d1b28");

void ctor85d1a3c(Raw85d1a3c *self)
{
    base85d1a3c(self);
    self->m_vptr = vtbl85d1a3c0;
    self->m_vptr20 = vtbl85d1a3c1;
    register int k __asm__("r0") = 128;
    *(char **)((char *)self + k) = vtbl85d1a3c2;
    k += 4;
    *(char **)((char *)self + k) = vtbl85d1a3c3;
    Log log(d_09ce17bc);
}

void dtor0_85d1b28(Raw85d1a3c *self)
{
    self->m_vptr = vtbl85d1a3c0;
    self->m_vptr20 = vtbl85d1a3c1;
    register int k __asm__("r0") = 128;
    *(char **)((char *)self + k) = vtbl85d1a3c2;
    k += 4;
    *(char **)((char *)self + k) = vtbl85d1a3c3;
    baseDtor85d1a3c(self);
    delete85d1a3c(self);
}

void d0_85d10bc(char *self)
{
    *(char **)self = vt85d101c0;
    *(char **)(self + 20) = vt85d101c1;
    *(char **)(self + 0x154) = vt85d101c2;
    char *a = self + 0x194;
    *(char **)a = vt85d101c3;
    char *b = self + 0x198;
    m1274(b);
    m12c0(b);
    m156c(a);
    base85d101c(self);
    delete85d1a3c(self);
}
