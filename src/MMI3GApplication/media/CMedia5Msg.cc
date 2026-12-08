/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN4M216nwEj=0x0807e738 _ZN4M216C1ERK6Addr16i=0x08f65d2c _ZN5M1108nwEj=0x0807e738 _ZN5M1108C1ERK6Addr16i=0x08f6c190 _ZN6Addr16D1Ev=0x0806b194 _ZN3M96nwEj=0x0807e738 _ZN3M96C1ERKiij=0x08f653c0 _ZN4M128nwEj=0x0807e738 _ZN4M128C1ERKiij=0x08f6b564 */

struct M96 {
    M96(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[96];
    int &word40() { return *(int *)(m_raw + 40); }
};

struct M128 {
    M128(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[128];
    int &word40() { return *(int *)(m_raw + 40); }
};

M96 *f08f636d4(void *self, unsigned *p) __asm__("FUN_08f636d4");
M96 *f08f636d4(void *self, unsigned *p)
{
    return new M96((const int &)p[2], 0x202, p[0]);
}

M128 *f08f690d8(void *self, unsigned *p) __asm__("FUN_08f690d8");
M128 *f08f690d8(void *self, unsigned *p)
{
    return new M128((const int &)p[2], 0x202, p[0]);
}

void post806ebec(void *self, M96 *m) __asm__("FUN_0806ebec");
void f08f631f8(void *self, unsigned *p) __asm__("FUN_08f631f8");
void f08f631f8(void *self, unsigned *p)
{
    M96 *m = new M96((const int &)p[2], 0x205, p[0]);
    m->word40() = p[1];
    post806ebec(self, m);
}

void post806ebec128(void *self, M128 *m) __asm__("FUN_0806ebec");
void f08f68a2c(void *self, unsigned *p) __asm__("FUN_08f68a2c");
void f08f68a2c(void *self, unsigned *p)
{
    M128 *m = new M128((const int &)p[2], 0x205, p[0]);
    m->word40() = p[1];
    post806ebec128(self, m);
}

struct Addr16 {
    int a[4];
    ~Addr16() __asm__("FUN_0806b194");
};
Addr16 getAddr(void *self) __asm__("FUN_0809313c");

struct M216 {
    M216(const Addr16 &a, int kind);
    void *operator new(unsigned size) throw();
    char m_raw[216];
};

M216 *f08f6401c(void *self, int kind) __asm__("FUN_08f6401c");
M216 *f08f6401c(void *self, int kind)
{
    Addr16 a = getAddr(self);
    return new M216(a, kind);
}

struct M1108 {
    M1108(const Addr16 &a, int kind);
    void *operator new(unsigned size) throw();
    char m_raw[1108];
};

M1108 *f08f6a238(void *self, int kind) __asm__("FUN_08f6a238");
M1108 *f08f6a238(void *self, int kind)
{
    Addr16 a = getAddr(self);
    return new M1108(a, kind);
}
