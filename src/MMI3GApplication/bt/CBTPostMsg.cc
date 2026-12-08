/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN4M184nwEj=0x0807e738 _ZN4M184C1ERKiij=0x0848b598 _ZN4M104nwEj=0x0807e738 _ZN4M104C1ERK6Addr16i=0x0848c084 _ZN6Addr16D1Ev=0x0806b194 _ZN3M60nwEj=0x0807e738 _ZN3M60C1ERKiij=0x0838e2c4 */

struct M184 {
    M184(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[184];
    int &word40() { return *(int *)(m_raw + 40); }
};

void post806ebec(void *self, M184 *m) __asm__("FUN_0806ebec");
void f084893ec(void *self, unsigned *p) __asm__("FUN_084893ec");
void f084893ec(void *self, unsigned *p)
{
    M184 *m = new M184((const int &)p[2], 0x205, p[0]);
    m->word40() = p[1];
    post806ebec(self, m);
}

struct Addr16 {
    int a[4];
    ~Addr16() __asm__("FUN_0806b194");
};
Addr16 getAddr(void *self) __asm__("FUN_0809313c");

struct M104 {
    M104(const Addr16 &a, int kind);
    void *operator new(unsigned size) throw();
    char m_raw[104];
};

M104 *f0848a664(void *self, int kind) __asm__("FUN_0848a664");
M104 *f0848a664(void *self, int kind)
{
    Addr16 a = getAddr(self);
    return new M104(a, kind);
}

struct M60 {
    M60(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[60];
};

M60 *f08f80888(void *self, unsigned *p) __asm__("FUN_08f80888");
M60 *f08f80888(void *self, unsigned *p)
{
    return new M60((const int &)p[2], 0x202, p[0]);
}
