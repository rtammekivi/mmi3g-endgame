/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9B0844eca8C2EiiiPiii=0x080936c8 _ZN9D0844eca8C1Eii=0x0844eca8 _ZTV9D0844eca8=0x0951bb08 _ZN9B0847c164C2EiiiPiii=0x080936c8 _ZN9D0847c164C1Eii=0x0847c164 _ZTV9D0847c164=0x0951e148 */
int *info0844eca8() __asm__("FUN_0844ec58");
class B0844eca8 {
public:
    B0844eca8(int a, int b, int kind, int *i, int x, int y);
    virtual ~B0844eca8();
    char m_[96];
};
class D0844eca8 : public B0844eca8 {
public:
    D0844eca8(int a, int b);
    virtual void f();
};
D0844eca8::D0844eca8(int a, int b) : B0844eca8(a, b, 8, info0844eca8(), 0, 0)
{
}

int *info0847c164() __asm__("FUN_0847c114");
class B0847c164 {
public:
    B0847c164(int a, int b, int kind, int *i, int x, int y);
    virtual ~B0847c164();
    char m_[96];
};
class D0847c164 : public B0847c164 {
public:
    D0847c164(int a, int b);
    virtual void f();
};
D0847c164::D0847c164(int a, int b) : B0847c164(a, b, 19, info0847c164(), 0, 0)
{
}

