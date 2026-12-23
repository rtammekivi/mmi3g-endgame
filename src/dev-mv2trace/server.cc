/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _Znwj=0x0804584c _ZN9H0804aa08C1EPv=0x0804aa08 _ZN9H0804a9e4C1EPv=0x0804a9e4 _ZN9H0804a9c0C1EPv=0x0804a9c0 _ZN9H0804a99cC1EPv=0x0804a99c _ZN9H0804a978C1EPv=0x0804a978 _ZN9H0804a954C1EPv=0x0804a954 _ZN9H0804a930C1EPv=0x0804a930 _ZN9M0804ce80C1Eii=0x0804ce80 _ZN9M0804bd9cC1Ei=0x0804bd9c _ZN9V0804e93cC1Ev=0x08047468 _ZN9D0804a3a4C1EPv=0x0804aa2c _ZN9Z08049e5cC1Ev=0x08049e5c _ZN9Y08045f44C1Ev=0x08045f44 _ZN9C08046574C1Eii=0x08046574 _ZN9M08049f30C1EP9D0804a3a4i=0x08049e80 _ZN9V080490fcC1Ev=0x080490d8 _ZN9B0804911cC2EP9X08049178=0x08049178 _ZN13CHBSortedListIi11CHBCompareNIiEEC1Ei=0x08047e24 _ZN13CHBSortedListIi11CHBCompareNIiEE6insertERKi=0x08048728 _ZN9L08047e64C1Ev=0x08047e64 _ZN9U08047a6cC1Ev=0x08047a6c _ZN9D08047d54C1EP9X08049178=0x08047ebc _ZN9D08047d548instanceEv=0x08047f6c _ZN9D08047d546notifyEi=0x08048790 _ZN9V08044668C1Ev=0x08044280 _ZN9V08044668D1Ev=0x08044296 _ZN6CHBMapI9E0804466810CHBCompareIS0_E9V08044668E6insertERKiRKS3_=0x08044f54 _Z17register_08044f90i=0x08044f90 */
#include "hb/CHBSortedList.h"

void *operator new(unsigned int size) throw();

struct H0804aa08 {
    int m[2];
    H0804aa08(void *owner);
};

struct H0804a9e4 {
    int m[2];
    H0804a9e4(void *owner);
};

struct H0804a9c0 {
    int m[2];
    H0804a9c0(void *owner);
};

struct H0804a99c {
    int m[2];
    H0804a99c(void *owner);
};

struct H0804a978 {
    int m[2];
    H0804a978(void *owner);
};

struct H0804a954 {
    int m[2];
    H0804a954(void *owner);
};

struct H0804a930 {
    int m[2];
    H0804a930(void *owner);
};

struct M0804ce80 {
    int m[2];
    M0804ce80(int a, int b);
};

struct M0804bd9c {
    int m[3];
    M0804bd9c(int a);
};

struct V0804e93c {
    int m[6];
    V0804e93c();
};

extern char post0804aa2c[] __asm__("d_08051920");

struct D0804a3a4 {
    H0804aa08 m0;
    H0804a9e4 m8;
    H0804a9c0 m16;
    H0804a99c m24;
    H0804a978 m32;
    H0804a954 m40;
    H0804a930 m48;
    D0804a3a4 *m56;
    short m60;
    int m64;
    int m68;
    int m72;
    M0804ce80 m76;
    int m84;
    int m88;
    char m_d[0x2064 - 92];
    void *m2064;
    M0804bd9c m2068;
    int m2074;
    void *m2078;
    V0804e93c m207c;
    void *m2094;
    D0804a3a4(void *owner);
};

D0804a3a4::D0804a3a4(void *owner)
    : m0(this), m8(this), m16(this), m24(this), m32(this), m40(this), m48(this), m56(this), m60(0), m64(0),
      m68(0), m72(0), m76(1, 0), m84(0), m88(0), m2064(post0804aa2c), m2068(0), m2074(0), m2078(owner), m2094(0)
{
}

struct Z08049e5c {
    int m[3];
    Z08049e5c();
};

struct Y08045f44 {
    int m[2];
    Y08045f44();
};

struct C08046574 {
    int m[8];
    C08046574(int a, int b);
};

struct M08049f30 {
    D0804a3a4 *m0;
    Z08049e5c m4;
    Z08049e5c m16;
    Y08045f44 m28;
    C08046574 m36;
    int m68;
    int m72;
    int m76;
    int m80;
    int m84;
    M08049f30(D0804a3a4 *a, int b);
};

M08049f30::M08049f30(D0804a3a4 *a, int b) : m0(a), m36(0, 0), m68(1), m72(b), m76(0), m80(0), m84(0)
{
    m0->m2094 = this;
}

struct V080490fc {
    int m_vt;
    V080490fc();
};

struct X08049178 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual int f6();
    virtual void f7();
    virtual int f8();
    virtual unsigned int f9();
};

struct O0804911c;

struct B0804911c {
    X08049178 *m0;
    V080490fc m4;
    D0804a3a4 m8;
    M08049f30 m20a0;
    int m20f8;
    O0804911c *m20fc;
    B0804911c(X08049178 *x);
};

B0804911c::B0804911c(X08049178 *x) : m0(x), m8(&m4), m20a0(&m8, x->f6()), m20f8(1), m20fc(0)
{
}

struct L08047e64 {
    int m[19];
    L08047e64();
};

struct U08047a6c {
    int m[15];
    U08047a6c();
};

extern template class CHBSortedList<int, CHBCompareN<int> >;

void send08047958(int to, char a, int b) __asm__("FUN_08047958");
X08049178 *get08043f40() __asm__("FUN_08043f40");

struct D08047d54 : B0804911c {
    int m2100;
    CHBSortedList<int, CHBCompareN<int> > m2104;
    int m211c;
    L08047e64 m2120;
    U08047a6c m216c;
    unsigned long long m21a8;
    unsigned long long m21b0;
    D08047d54(X08049178 *x);
    int start() __asm__("FUN_08047e84");
    void notify(int id);
    static D08047d54 *instance();
};

D08047d54::D08047d54(X08049178 *x)
    : B0804911c(x), m2100(0), m2104(0), m211c(x->f8() ^ 1), m21a8(x->f9() * 1000000000ULL), m21b0(0)
{
    m2100 = start();
}

extern D08047d54 *instance08047f6c __asm__("d_080504c8");

D08047d54 *D08047d54::instance()
{
    if (!instance08047f6c) {
        X08049178 *x = get08043f40();
        instance08047f6c = new D08047d54(x);
    }
    return instance08047f6c;
}

void D08047d54::notify(int id)
{
    m2104.insert(id);
    if (m211c)
        send08047958(id, 1, 0);
}

extern "C" {
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
}

struct V08044668 {
    int m[3];
    V08044668();
    ~V08044668();
};

struct E08044668 {
    E08044668(const int &a, const V08044668 &b);
    ~E08044668();
    char m_d[16];
};

extern template class CHBSortedList<E08044668, CHBCompare<E08044668> >;
extern template class CHBMap<E08044668, CHBCompare<E08044668>, V08044668>;

extern CHBMap<E08044668, CHBCompare<E08044668>, V08044668> map08044f90 __asm__("d_080518cc");
extern char mutex08044f90[] __asm__("d_080518f0");

void register_08044f90(int id)
{
    pthread_mutex_lock(mutex08044f90);
    {
        V08044668 value;
        map08044f90.insert(id, value);
        pthread_mutex_unlock(mutex08044f90);
    }
    D08047d54::instance()->notify(id);
}
