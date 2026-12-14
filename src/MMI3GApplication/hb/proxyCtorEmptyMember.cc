/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9B080887b0C2EiiiPiii=0x080936c8 _ZN9D080887b0C1Eii=0x080887b0 _ZTV9D080887b0=0x093d6cb4 _ZN9B08524a28C2EiiiPiii=0x080936c8 _ZN9D08524a28C1Eii=0x08524a28 _ZTV9D08524a28=0x0954efd8 _ZN9B085421d4C2EiiiPiii=0x080936c8 _ZN9D085421d4C1Eii=0x085421d4 _ZTV9D085421d4=0x09554aa4 _ZN9B085f37e0C2EiiiPiii=0x080936c8 _ZN9D085f37e0C1Eii=0x085f37e0 _ZTV9D085f37e0=0x0959a2f8 _ZN9B085f5bb8C2EiiiPiii=0x080936c8 _ZN9D085f5bb8C1Eii=0x085f5bb8 _ZTV9D085f5bb8=0x0959a550 _ZN9B086bfcbcC2EiiiPiii=0x080936c8 _ZN9D086bfcbcC1Eii=0x086bfcbc _ZTV9D086bfcbc=0x095c698c _ZN9B08705b40C2EiiiPiii=0x080936c8 _ZN9D08705b40C1Eii=0x08705b40 _ZTV9D08705b40=0x095d73fc _ZN9B088d2c8cC2EiiiPiii=0x080936c8 _ZN9D088d2c8cC1Eii=0x088d2c8c _ZTV9D088d2c8c=0x096a5508 _ZN9B088d3df4C2EiiiPiii=0x080936c8 _ZN9D088d3df4C1Eii=0x088d3df4 _ZTV9D088d3df4=0x096a5700 _ZN9B089c8368C2EiiiPiii=0x080936c8 _ZN9D089c8368C1Eii=0x089c8368 _ZTV9D089c8368=0x0971d6a4 _ZN9B08d22f58C2EiiiPiii=0x080936c8 _ZN9D08d22f58C1Eii=0x08d22f58 _ZTV9D08d22f58=0x09832aa4 _ZN9B08d25eccC2EiiiPiii=0x080936c8 _ZN9D08d25eccC1Eii=0x08d25ecc _ZTV9D08d25ecc=0x09832e1c _ZN9B08dd3cc8C2EiiiPiii=0x080936c8 _ZN9D08dd3cc8C1Eii=0x08dd3cc8 _ZTV9D08dd3cc8=0x098523ac _ZN9B08deedbcC2EiiiPiii=0x080936c8 _ZN9D08deedbcC1Eii=0x08deedbc _ZTV9D08deedbc=0x098595e8 _ZN9B08e452d8C2EiiiPiii=0x080936c8 _ZN9D08e452d8C1Eii=0x08e452d8 _ZTV9D08e452d8=0x0986bc74 _ZN9B08e4d760C2EiiiPiii=0x080936c8 _ZN9D08e4d760C1Eii=0x08e4d760 _ZTV9D08e4d760=0x0986ca8c _ZN9B08fde1f8C2EiiiPiii=0x080936c8 _ZN9D08fde1f8C1Eii=0x08fde1f8 _ZTV9D08fde1f8=0x099700b8 _ZN9B08fe30b4C2EiiiPiii=0x080936c8 _ZN9D08fe30b4C1Eii=0x08fe30b4 _ZTV9D08fe30b4=0x099707a4 _ZN9B0902a5f8C2EiiiPiii=0x080936c8 _ZN9D0902a5f8C1Eii=0x0902a5f8 _ZTV9D0902a5f8=0x0997c6cc _ZN9B0902df78C2EiiiPiii=0x080936c8 _ZN9D0902df78C1Eii=0x0902df78 _ZTV9D0902df78=0x0997cbd8 _ZN9B0902f0bcC2EiiiPiii=0x080936c8 _ZN9D0902f0bcC1Eii=0x0902f0bc _ZTV9D0902f0bc=0x0997cddc _ZN9B0906d850C2EiiiPiii=0x080936c8 _ZN9D0906d850C1Eii=0x0906d850 _ZTV9D0906d850=0x0998bea0 _ZN9B09131fecC2EiiiPiii=0x080936c8 _ZN9D09131fecC1Eii=0x09131fec _ZTV9D09131fec=0x099d266c _ZN9B091c6a2cC2EiiiPiii=0x080936c8 _ZN9D091c6a2cC1Eii=0x091c6a2c _ZTV9D091c6a2c=0x099daf38 _ZN9B091c994cC2EiiiPiii=0x080936c8 _ZN9D091c994cC1Eii=0x091c994c _ZTV9D091c994c=0x099db304 _ZN9B091cb7f0C2EiiiPiii=0x080936c8 _ZN9D091cb7f0C1Eii=0x091cb7f0 _ZTV9D091cb7f0=0x099db59c _ZN9B091d2da4C2EiiiPiii=0x080936c8 _ZN9D091d2da4C1Eii=0x091d2da4 _ZTV9D091d2da4=0x099dbf80 _ZN9B093bcad8C2EiiiPiii=0x080936c8 _ZN9D093bcad8C1Eii=0x093bcad8 _ZTV9D093bcad8=0x09a26a18 */
struct E {
    E() {}
};

int *info080887b0() __asm__("FUN_08088758");
class B080887b0 {
public:
    B080887b0(int a, int b, int kind, int *i, int x, int y);
    virtual ~B080887b0();
    char m_[96];
};
class D080887b0 : public B080887b0 {
public:
    D080887b0(int a, int b);
    virtual void f();
};
D080887b0::D080887b0(int a, int b) : B080887b0(a, b, 8, info080887b0(), (int)this + 108, (int)this + 116)
{
}

int *info08524a28() __asm__("FUN_085249d8");
class B08524a28 {
public:
    B08524a28(int a, int b, int kind, int *i, int x, int y);
    virtual ~B08524a28();
    char m_[96];
};
class D08524a28 : public B08524a28 {
public:
    D08524a28(int a, int b);
    virtual void f();
};
D08524a28::D08524a28(int a, int b) : B08524a28(a, b, 3, info08524a28(), (int)this + 104, 0)
{
}

int *info085421d4() __asm__("FUN_08542188");
class B085421d4 {
public:
    B085421d4(int a, int b, int kind, int *i, int x, int y);
    virtual ~B085421d4();
    char m_[96];
};
class D085421d4 : public B085421d4 {
public:
    D085421d4(int a, int b);
    virtual void f();
};
D085421d4::D085421d4(int a, int b) : B085421d4(a, b, 1, info085421d4(), 0, 0)
{
}

int *info085f37e0() __asm__("FUN_085f3788");
class B085f37e0 {
public:
    B085f37e0(int a, int b, int kind, int *i, int x, int y);
    virtual ~B085f37e0();
    char m_[96];
};
class D085f37e0 : public B085f37e0 {
public:
    D085f37e0(int a, int b);
    virtual void f();
};
D085f37e0::D085f37e0(int a, int b) : B085f37e0(a, b, 8, info085f37e0(), (int)this + 104, (int)this + 108)
{
}

int *info085f5bb8() __asm__("FUN_085f5b5c");
class B085f5bb8 {
public:
    B085f5bb8(int a, int b, int kind, int *i, int x, int y);
    virtual ~B085f5bb8();
    char m_[96];
};
class D085f5bb8 : public B085f5bb8 {
public:
    D085f5bb8(int a, int b);
    virtual void f();
};
D085f5bb8::D085f5bb8(int a, int b) : B085f5bb8(a, b, 31, info085f5bb8(), 0, (int)this + 100)
{
}

int *info086bfcbc() __asm__("FUN_086bfc70");
class B086bfcbc {
public:
    B086bfcbc(int a, int b, int kind, int *i, int x, int y);
    virtual ~B086bfcbc();
    char m_[96];
};
class D086bfcbc : public B086bfcbc {
public:
    D086bfcbc(int a, int b);
    virtual void f();
};
D086bfcbc::D086bfcbc(int a, int b) : B086bfcbc(a, b, 1, info086bfcbc(), 0, 0)
{
}

int *info08705b40() __asm__("FUN_08705ae8");
class B08705b40 {
public:
    B08705b40(int a, int b, int kind, int *i, int x, int y);
    virtual ~B08705b40();
    char m_[96];
};
class D08705b40 : public B08705b40 {
public:
    D08705b40(int a, int b);
    virtual void f();
};
D08705b40::D08705b40(int a, int b) : B08705b40(a, b, 3, info08705b40(), 0, (int)this + 100)
{
}

int *info088d2c8c() __asm__("FUN_088d2c3c");
class B088d2c8c {
public:
    B088d2c8c(int a, int b, int kind, int *i, int x, int y);
    virtual ~B088d2c8c();
    char m_[96];
};
class D088d2c8c : public B088d2c8c {
public:
    D088d2c8c(int a, int b);
    virtual void f();
};
D088d2c8c::D088d2c8c(int a, int b) : B088d2c8c(a, b, 2, info088d2c8c(), 0, 0)
{
}

int *info088d3df4() __asm__("FUN_088d3da0");
class B088d3df4 {
public:
    B088d3df4(int a, int b, int kind, int *i, int x, int y);
    virtual ~B088d3df4();
    char m_[96];
};
class D088d3df4 : public B088d3df4 {
public:
    D088d3df4(int a, int b);
    virtual void f();
};
D088d3df4::D088d3df4(int a, int b) : B088d3df4(a, b, 2, info088d3df4(), 0, 0)
{
}

int *info089c8368() __asm__("FUN_089c8320");
class B089c8368 {
public:
    B089c8368(int a, int b, int kind, int *i, int x, int y);
    virtual ~B089c8368();
    char m_[96];
};
class D089c8368 : public B089c8368 {
public:
    D089c8368(int a, int b);
    virtual void f();
};
D089c8368::D089c8368(int a, int b) : B089c8368(a, b, 0, info089c8368(), 0, 0)
{
}

int *info08d22f58() __asm__("FUN_08d22f04");
class B08d22f58 {
public:
    B08d22f58(int a, int b, int kind, int *i, int x, int y);
    virtual ~B08d22f58();
    char m_[96];
};
class D08d22f58 : public B08d22f58 {
public:
    D08d22f58(int a, int b);
    virtual void f();
};
D08d22f58::D08d22f58(int a, int b) : B08d22f58(a, b, 7, info08d22f58(), 0, 0)
{
}

int *info08d25ecc() __asm__("FUN_08d25e74");
class B08d25ecc {
public:
    B08d25ecc(int a, int b, int kind, int *i, int x, int y);
    virtual ~B08d25ecc();
    char m_[96];
};
class D08d25ecc : public B08d25ecc {
public:
    D08d25ecc(int a, int b);
    virtual void f();
};
D08d25ecc::D08d25ecc(int a, int b) : B08d25ecc(a, b, 15, info08d25ecc(), (int)this + 108, 0)
{
}

int *info08dd3cc8() __asm__("FUN_08dd3c80");
class B08dd3cc8 {
public:
    B08dd3cc8(int a, int b, int kind, int *i, int x, int y);
    virtual ~B08dd3cc8();
    char m_[96];
};
class D08dd3cc8 : public B08dd3cc8 {
public:
    D08dd3cc8(int a, int b);
    virtual void f();
};
D08dd3cc8::D08dd3cc8(int a, int b) : B08dd3cc8(a, b, 1, info08dd3cc8(), (int)this + 104, 0)
{
}

int *info08deedbc() __asm__("FUN_08deed68");
class B08deedbc {
public:
    B08deedbc(int a, int b, int kind, int *i, int x, int y);
    virtual ~B08deedbc();
    char m_[96];
};
class D08deedbc : public B08deedbc {
public:
    D08deedbc(int a, int b);
    virtual void f();
};
D08deedbc::D08deedbc(int a, int b) : B08deedbc(a, b, 2, info08deedbc(), 0, (int)this + 100)
{
}

int *info08e452d8() __asm__("FUN_08e45288");
class B08e452d8 {
public:
    B08e452d8(int a, int b, int kind, int *i, int x, int y);
    virtual ~B08e452d8();
    char m_[96];
};
class D08e452d8 : public B08e452d8 {
public:
    D08e452d8(int a, int b);
    virtual void f();
};
D08e452d8::D08e452d8(int a, int b) : B08e452d8(a, b, 4, info08e452d8(), (int)this + 104, 0)
{
}

int *info08e4d760() __asm__("FUN_08e4d708");
class B08e4d760 {
public:
    B08e4d760(int a, int b, int kind, int *i, int x, int y);
    virtual ~B08e4d760();
    char m_[96];
};
class D08e4d760 : public B08e4d760 {
public:
    D08e4d760(int a, int b);
    virtual void f();
};
D08e4d760::D08e4d760(int a, int b) : B08e4d760(a, b, 8, info08e4d760(), (int)this + 108, 0)
{
}

int *info08fde1f8() __asm__("FUN_08fde19c");
class B08fde1f8 {
public:
    B08fde1f8(int a, int b, int kind, int *i, int x, int y);
    virtual ~B08fde1f8();
    char m_[96];
};
class D08fde1f8 : public B08fde1f8 {
public:
    D08fde1f8(int a, int b);
    virtual void f();
};
D08fde1f8::D08fde1f8(int a, int b) : B08fde1f8(a, b, 9, info08fde1f8(), 0, (int)this + 100)
{
}

int *info08fe30b4() __asm__("FUN_08fe305c");
class B08fe30b4 {
public:
    B08fe30b4(int a, int b, int kind, int *i, int x, int y);
    virtual ~B08fe30b4();
    char m_[96];
};
class D08fe30b4 : public B08fe30b4 {
public:
    D08fe30b4(int a, int b);
    virtual void f();
};
D08fe30b4::D08fe30b4(int a, int b) : B08fe30b4(a, b, 9, info08fe30b4(), (int)this + 104, (int)this + 108)
{
}

int *info0902a5f8() __asm__("FUN_0902a5a8");
class B0902a5f8 {
public:
    B0902a5f8(int a, int b, int kind, int *i, int x, int y);
    virtual ~B0902a5f8();
    char m_[96];
};
class D0902a5f8 : public B0902a5f8 {
public:
    D0902a5f8(int a, int b);
    virtual void f();
};
D0902a5f8::D0902a5f8(int a, int b) : B0902a5f8(a, b, 5, info0902a5f8(), (int)this + 104, 0)
{
}

int *info0902df78() __asm__("FUN_0902df2c");
class B0902df78 {
public:
    B0902df78(int a, int b, int kind, int *i, int x, int y);
    virtual ~B0902df78();
    char m_[96];
};
class D0902df78 : public B0902df78 {
public:
    D0902df78(int a, int b);
    virtual void f();
};
D0902df78::D0902df78(int a, int b) : B0902df78(a, b, 1, info0902df78(), 0, 0)
{
}

int *info0902f0bc() __asm__("FUN_0902f070");
class B0902f0bc {
public:
    B0902f0bc(int a, int b, int kind, int *i, int x, int y);
    virtual ~B0902f0bc();
    char m_[96];
};
class D0902f0bc : public B0902f0bc {
public:
    D0902f0bc(int a, int b);
    virtual void f();
};
D0902f0bc::D0902f0bc(int a, int b) : B0902f0bc(a, b, 1, info0902f0bc(), 0, 0)
{
}

int *info0906d850() __asm__("FUN_0906d7f8");
class B0906d850 {
public:
    B0906d850(int a, int b, int kind, int *i, int x, int y);
    virtual ~B0906d850();
    char m_[96];
};
class D0906d850 : public B0906d850 {
public:
    D0906d850(int a, int b);
    virtual void f();
};
D0906d850::D0906d850(int a, int b) : B0906d850(a, b, 5, info0906d850(), 0, (int)this + 100)
{
}

int *info09131fec() __asm__("FUN_09131f90");
class B09131fec {
public:
    B09131fec(int a, int b, int kind, int *i, int x, int y);
    virtual ~B09131fec();
    char m_[96];
};
class D09131fec : public B09131fec {
public:
    D09131fec(int a, int b);
    virtual void f();
};
D09131fec::D09131fec(int a, int b) : B09131fec(a, b, 14, info09131fec(), (int)this + 104, (int)this + 108)
{
}

int *info091c6a2c() __asm__("FUN_091c69d4");
class B091c6a2c {
public:
    B091c6a2c(int a, int b, int kind, int *i, int x, int y);
    virtual ~B091c6a2c();
    char m_[96];
};
class D091c6a2c : public B091c6a2c {
public:
    D091c6a2c(int a, int b);
    virtual void f();
};
D091c6a2c::D091c6a2c(int a, int b) : B091c6a2c(a, b, 7, info091c6a2c(), (int)this + 108, (int)this + 116)
{
}

int *info091c994c() __asm__("FUN_091c98f8");
class B091c994c {
public:
    B091c994c(int a, int b, int kind, int *i, int x, int y);
    virtual ~B091c994c();
    char m_[96];
};
class D091c994c : public B091c994c {
public:
    D091c994c(int a, int b);
    virtual void f();
};
D091c994c::D091c994c(int a, int b) : B091c994c(a, b, 4, info091c994c(), (int)this + 104, (int)this + 108)
{
}

int *info091cb7f0() __asm__("FUN_091cb794");
class B091cb7f0 {
public:
    B091cb7f0(int a, int b, int kind, int *i, int x, int y);
    virtual ~B091cb7f0();
    char m_[96];
};
class D091cb7f0 : public B091cb7f0 {
public:
    D091cb7f0(int a, int b);
    virtual void f();
};
D091cb7f0::D091cb7f0(int a, int b) : B091cb7f0(a, b, 11, info091cb7f0(), (int)this + 108, (int)this + 116)
{
}

int *info091d2da4() __asm__("FUN_091d2d58");
class B091d2da4 {
public:
    B091d2da4(int a, int b, int kind, int *i, int x, int y);
    virtual ~B091d2da4();
    char m_[96];
};
class D091d2da4 : public B091d2da4 {
public:
    D091d2da4(int a, int b);
    virtual void f();
};
D091d2da4::D091d2da4(int a, int b) : B091d2da4(a, b, 2, info091d2da4(), (int)this + 104, 0)
{
}

int *info093bcad8() __asm__("FUN_093bca90");
class B093bcad8 {
public:
    B093bcad8(int a, int b, int kind, int *i, int x, int y);
    virtual ~B093bcad8();
    char m_[96];
};
class D093bcad8 : public B093bcad8 {
public:
    D093bcad8(int a, int b);
    virtual void f();
};
D093bcad8::D093bcad8(int a, int b) : B093bcad8(a, b, 0, info093bcad8(), 0, 0)
{
}

