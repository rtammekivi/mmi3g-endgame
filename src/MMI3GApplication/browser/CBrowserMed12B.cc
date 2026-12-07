/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7Node12BnwEj=0x0807e738 _ZN7Node12BC1Ev=0x08081b74 _ZN7Node12BC1Ei=0x083a87ac _ZdlPv=0x0807e414 */

struct Node12B {
    Node12B();
    Node12B(int a);
    void *operator new(unsigned size) throw();
    char m_0[8];
};

struct Holder12B {
    Node12B *m_0;
    int m_4;
    int m_8;
    int m_12;
};

void dtor12B(Node12B *p) __asm__("FUN_08081b8c");
void f083acbcc(Holder12B *self) __asm__("FUN_083acbcc");
void f083acc08(Holder12B *self) __asm__("FUN_083acc08");
void f083a87c0(Holder12B *self, int a) __asm__("FUN_083a87c0");

void f083acbcc(Holder12B *self)
{
    self->m_0 = new Node12B();
    self->m_4 = -1;
    self->m_8 = -1;
    self->m_12 = -1;
}

void f083acc08(Holder12B *self)
{
    if (self->m_0) {
        dtor12B(self->m_0);
        ::operator delete(self->m_0);
    }
}

void f083a87c0(Holder12B *self, int a)
{
    self->m_0 = 0;
    if (a)
        self->m_0 = new Node12B(a);
}
