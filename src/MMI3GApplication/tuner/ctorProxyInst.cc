/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9B0838dddcC2EiiiPiii=0x080936c8 _ZN9D0838dddcC1Eii=0x0838dddc _ZTV9D0838dddc=0x094e72a4 _ZN9B09080d08C2EiiiPiii=0x080936c8 _ZN9D09080d08C1Eii=0x09080d08 _ZTV9D09080d08=0x0998e76c _ZN9B09089c10C2EiiiPiii=0x080936c8 _ZN9D09089c10C1Eii=0x09089c10 _ZTV9D09089c10=0x0998f318 _ZN9B09167650C2EiiiPiii=0x080936c8 _ZN9D09167650C1Eii=0x09167650 _ZTV9D09167650=0x099d5088 _ZN9B09173ee8C2EiiiPiii=0x080936c8 _ZN9D09173ee8C1Eii=0x09173ee8 _ZTV9D09173ee8=0x099d59ec _ZN9B09177f64C2EiiiPiii=0x080936c8 _ZN9D09177f64C1Eii=0x09177f64 _ZTV9D09177f64=0x099d5e5c _ZN9B0917bab8C2EiiiPiii=0x080936c8 _ZN9D0917bab8C1Eii=0x0917bab8 _ZTV9D0917bab8=0x099d62e8 _ZN9B0917d158C2EiiiPiii=0x080936c8 _ZN9D0917d158C1Eii=0x0917d158 _ZTV9D0917d158=0x099d65c0 _ZN9B0917febcC2EiiiPiii=0x080936c8 _ZN9D0917febcC1Eii=0x0917febc _ZTV9D0917febc=0x099d6a28 _ZN9B09188e64C2EiiiPiii=0x080936c8 _ZN9D09188e64C1Eii=0x09188e64 _ZTV9D09188e64=0x099d7234 _ZN9B0918a2b0C2EiiiPiii=0x080936c8 _ZN9D0918a2b0C1Eii=0x0918a2b0 _ZTV9D0918a2b0=0x099d7400 _ZN9B0918b764C2EiiiPiii=0x080936c8 _ZN9D0918b764C1Eii=0x0918b764 _ZTV9D0918b764=0x099d75c8 _ZN9B09193858C2EiiiPiii=0x080936c8 _ZN9D09193858C1Eii=0x09193858 _ZTV9D09193858=0x099d7c90 _ZN9B0919d49cC2EiiiPiii=0x080936c8 _ZN9D0919d49cC1Eii=0x0919d49c _ZTV9D0919d49c=0x099d8964 _ZN9B091a4fdcC2EiiiPiii=0x080936c8 _ZN9D091a4fdcC1Eii=0x091a4fdc _ZTV9D091a4fdc=0x099d9238 _ZN9B091b738cC2EiiiPiii=0x080936c8 _ZN9D091b738cC1Eii=0x091b738c _ZTV9D091b738c=0x099da0e4 _ZN9B091c83ccC2EiiiPiii=0x080936c8 _ZN9D091c83ccC1Eii=0x091c83cc _ZTV9D091c83cc=0x099db144 */
int *info0838dddc() __asm__("FUN_0838dd8c");
class B0838dddc {
public:
    B0838dddc(int a, int b, int kind, int *i, int x, int y);
    virtual ~B0838dddc();
    char m_[96];
};
class D0838dddc : public B0838dddc {
public:
    D0838dddc(int a, int b);
    virtual void f();
};
D0838dddc::D0838dddc(int a, int b) : B0838dddc(a, b, 5, info0838dddc(), 0, 0)
{
}

int *info09080d08() __asm__("FUN_09080cc0");
class B09080d08 {
public:
    B09080d08(int a, int b, int kind, int *i, int x, int y);
    virtual ~B09080d08();
    char m_[96];
};
class D09080d08 : public B09080d08 {
public:
    D09080d08(int a, int b);
    virtual void f();
};
D09080d08::D09080d08(int a, int b) : B09080d08(a, b, 0, info09080d08(), 0, 0)
{
}

int *info09089c10() __asm__("FUN_09089bc0");
class B09089c10 {
public:
    B09089c10(int a, int b, int kind, int *i, int x, int y);
    virtual ~B09089c10();
    char m_[96];
};
class D09089c10 : public B09089c10 {
public:
    D09089c10(int a, int b);
    virtual void f();
};
D09089c10::D09089c10(int a, int b) : B09089c10(a, b, 2, info09089c10(), 0, 0)
{
}

int *info09167650() __asm__("FUN_091675fc");
class B09167650 {
public:
    B09167650(int a, int b, int kind, int *i, int x, int y);
    virtual ~B09167650();
    char m_[96];
};
class D09167650 : public B09167650 {
public:
    D09167650(int a, int b);
    virtual void f();
};
D09167650::D09167650(int a, int b) : B09167650(a, b, 2, info09167650(), 0, 0)
{
}

int *info09173ee8() __asm__("FUN_09173e98");
class B09173ee8 {
public:
    B09173ee8(int a, int b, int kind, int *i, int x, int y);
    virtual ~B09173ee8();
    char m_[96];
};
class D09173ee8 : public B09173ee8 {
public:
    D09173ee8(int a, int b);
    virtual void f();
};
D09173ee8::D09173ee8(int a, int b) : B09173ee8(a, b, 3, info09173ee8(), 0, 0)
{
}

int *info09177f64() __asm__("FUN_09177f0c");
class B09177f64 {
public:
    B09177f64(int a, int b, int kind, int *i, int x, int y);
    virtual ~B09177f64();
    char m_[96];
};
class D09177f64 : public B09177f64 {
public:
    D09177f64(int a, int b);
    virtual void f();
};
D09177f64::D09177f64(int a, int b) : B09177f64(a, b, 30, info09177f64(), 0, (int)this + 100)
{
}

int *info0917bab8() __asm__("FUN_0917ba5c");
class B0917bab8 {
public:
    B0917bab8(int a, int b, int kind, int *i, int x, int y);
    virtual ~B0917bab8();
    char m_[96];
};
class D0917bab8 : public B0917bab8 {
public:
    D0917bab8(int a, int b);
    virtual void f();
};
D0917bab8::D0917bab8(int a, int b) : B0917bab8(a, b, 29, info0917bab8(), 0, (int)this + 100)
{
}

int *info0917d158() __asm__("FUN_0917d110");
class B0917d158 {
public:
    B0917d158(int a, int b, int kind, int *i, int x, int y);
    virtual ~B0917d158();
    char m_[96];
};
class D0917d158 : public B0917d158 {
public:
    D0917d158(int a, int b);
    virtual void f();
};
D0917d158::D0917d158(int a, int b) : B0917d158(a, b, 0, info0917d158(), 0, 0)
{
}

int *info0917febc() __asm__("FUN_0917fe70");
class B0917febc {
public:
    B0917febc(int a, int b, int kind, int *i, int x, int y);
    virtual ~B0917febc();
    char m_[96];
};
class D0917febc : public B0917febc {
public:
    D0917febc(int a, int b);
    virtual void f();
};
D0917febc::D0917febc(int a, int b) : B0917febc(a, b, 1, info0917febc(), 0, 0)
{
}

int *info09188e64() __asm__("FUN_09188e14");
class B09188e64 {
public:
    B09188e64(int a, int b, int kind, int *i, int x, int y);
    virtual ~B09188e64();
    char m_[96];
};
class D09188e64 : public B09188e64 {
public:
    D09188e64(int a, int b);
    virtual void f();
};
D09188e64::D09188e64(int a, int b) : B09188e64(a, b, 6, info09188e64(), (int)this + 112, 0)
{
}

int *info0918a2b0() __asm__("FUN_0918a25c");
class B0918a2b0 {
public:
    B0918a2b0(int a, int b, int kind, int *i, int x, int y);
    virtual ~B0918a2b0();
    char m_[96];
};
class D0918a2b0 : public B0918a2b0 {
public:
    D0918a2b0(int a, int b);
    virtual void f();
};
D0918a2b0::D0918a2b0(int a, int b) : B0918a2b0(a, b, 2, info0918a2b0(), 0, (int)this + 100)
{
}

int *info0918b764() __asm__("FUN_0918b710");
class B0918b764 {
public:
    B0918b764(int a, int b, int kind, int *i, int x, int y);
    virtual ~B0918b764();
    char m_[96];
};
class D0918b764 : public B0918b764 {
public:
    D0918b764(int a, int b);
    virtual void f();
};
D0918b764::D0918b764(int a, int b) : B0918b764(a, b, 4, info0918b764(), 0, (int)this + 100)
{
}

int *info09193858() __asm__("FUN_09193808");
class B09193858 {
public:
    B09193858(int a, int b, int kind, int *i, int x, int y);
    virtual ~B09193858();
    char m_[96];
};
class D09193858 : public B09193858 {
public:
    D09193858(int a, int b);
    virtual void f();
};
D09193858::D09193858(int a, int b) : B09193858(a, b, 4, info09193858(), (int)this + 112, 0)
{
}

int *info0919d49c() __asm__("FUN_0919d44c");
class B0919d49c {
public:
    B0919d49c(int a, int b, int kind, int *i, int x, int y);
    virtual ~B0919d49c();
    char m_[96];
};
class D0919d49c : public B0919d49c {
public:
    D0919d49c(int a, int b);
    virtual void f();
};
D0919d49c::D0919d49c(int a, int b) : B0919d49c(a, b, 4, info0919d49c(), (int)this + 104, 0)
{
}

int *info091a4fdc() __asm__("FUN_091a4f8c");
class B091a4fdc {
public:
    B091a4fdc(int a, int b, int kind, int *i, int x, int y);
    virtual ~B091a4fdc();
    char m_[96];
};
class D091a4fdc : public B091a4fdc {
public:
    D091a4fdc(int a, int b);
    virtual void f();
};
D091a4fdc::D091a4fdc(int a, int b) : B091a4fdc(a, b, 4, info091a4fdc(), (int)this + 108, 0)
{
}

int *info091b738c() __asm__("FUN_091b7344");
class B091b738c {
public:
    B091b738c(int a, int b, int kind, int *i, int x, int y);
    virtual ~B091b738c();
    char m_[96];
};
class D091b738c : public B091b738c {
public:
    D091b738c(int a, int b);
    virtual void f();
};
D091b738c::D091b738c(int a, int b) : B091b738c(a, b, 2, info091b738c(), (int)this + 108, 0)
{
}

int *info091c83cc() __asm__("FUN_091c8374");
class B091c83cc {
public:
    B091c83cc(int a, int b, int kind, int *i, int x, int y);
    virtual ~B091c83cc();
    char m_[96];
};
class D091c83cc : public B091c83cc {
public:
    D091c83cc(int a, int b);
    virtual void f();
};
D091c83cc::D091c83cc(int a, int b) : B091c83cc(a, b, 3, info091c83cc(), 0, (int)this + 100)
{
}

