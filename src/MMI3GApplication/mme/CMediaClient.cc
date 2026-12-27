/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CMediaClientBaseC2EPKc=0x08dd5a44 _ZTV12CMediaClient=0x095e5160 _ZN12CMediaClientD0Ev=0x08768234 _ZN16CMediaClientBaseD2Ev=0x08dd5780 _ZN12CMediaClientC1EPKc=0x08767fb8 */

class CMediaBase0 {
public:
    virtual ~CMediaBase0();
    virtual void f0_0();
    virtual void f0_1();
    virtual void f0_2();
    virtual void f0_3();
    virtual void f0_4();
    virtual void f0_5();
    virtual void f0_6();
    virtual void f0_7();
    virtual void f0_8();
    virtual void f0_9();
    virtual void f0_10();
    virtual void f0_11();
    virtual void f0_12();
    virtual void f0_13();
    virtual void f0_14();
    virtual void f0_15();
    virtual void f0_16();
    virtual void f0_17();
    virtual void f0_18();
    virtual void f0_19();

private:
    int m_4[28];
};

class CMediaBase1 {
public:
    virtual void f1_0();
    virtual void f1_1();
    virtual void f1_2();
    virtual void f1_3();
    virtual void f1_4();
    virtual void f1_5();
    virtual void f1_6();
    virtual void f1_7();
    virtual void f1_8();
    virtual void f1_9();
    virtual void f1_10();
    virtual void f1_11();
    virtual void f1_12();
    virtual void f1_13();

private:
    int m_4[30];
};

class CMediaBase2 {
public:
    virtual void f2_0();
    virtual void f2_1();
    virtual void f2_2();
    virtual void f2_3();
    virtual void f2_4();
    virtual void f2_5();
    virtual void f2_6();
    virtual void f2_7();
    virtual void f2_8();
    virtual void f2_9();
    virtual void f2_10();
    virtual void f2_11();
    virtual void f2_12();
    virtual void f2_13();
    virtual void f2_14();
    virtual void f2_15();

private:
    int m_4[29];
};

class CMediaBase3 {
public:
    virtual void f3_0();
    virtual void f3_1();
    virtual void f3_2();
    virtual void f3_3();
    virtual void f3_4();
    virtual void f3_5();

private:
    int m_4[26];
};

class CMediaBase4 {
public:
    virtual void f4_0();
    virtual void f4_1();
    virtual void f4_2();
    virtual void f4_3();
    virtual void f4_4();
    virtual void f4_5();
    virtual void f4_6();
    virtual void f4_7();
    virtual void f4_8();
    virtual void f4_9();
    virtual void f4_10();
    virtual void f4_11();
    virtual void f4_12();
    virtual void f4_13();
    virtual void f4_14();

private:
    int m_4[37];
};

class CMediaBase5 {
public:
    virtual void f5_0();
    virtual void f5_1();

private:
    int m_4[4];
};

class CMediaBase6 {
public:
    virtual void f6_0();
    virtual void f6_1();
    virtual void f6_2();

private:
    int m_4[3];
};

class CMediaBase7 {
public:
    virtual void f7_0();
    virtual void f7_1();
    virtual void f7_2();

private:
    int m_4[3];
};

class CMediaBase8 {
public:
    virtual void f8_0();
    virtual void f8_1();
    virtual void f8_2();

private:
    int m_4[3];
};

class CMediaBase9 {
public:
    virtual void f9_0();
    virtual void f9_1();
    virtual void f9_2();

private:
    int m_4[3];
};

class CMediaBase10 {
public:
    virtual void f10_0();
    virtual void f10_1();
    virtual void f10_2();

private:
    int m_4[3];
};

class CMediaBase11 {
public:
    virtual void f11_0();
    virtual void f11_1();
    virtual void f11_2();

private:
    int m_4[3];
};

class CMediaClientBase : public CMediaBase0, public CMediaBase1, public CMediaBase2, public CMediaBase3, public CMediaBase4, public CMediaBase5, public CMediaBase6, public CMediaBase7, public CMediaBase8, public CMediaBase9, public CMediaBase10, public CMediaBase11 {
public:
    CMediaClientBase(const char *name);
    virtual ~CMediaClientBase();
};

class CMediaClient : public CMediaClientBase {
public:
    CMediaClient(const char *name);
    virtual void c_0();
    virtual ~CMediaClient();
    void operator delete(void *client) __asm__("FUN_0807e414");
};

CMediaClient::CMediaClient(const char *name)
    : CMediaClientBase(name)
{
}

CMediaClient::~CMediaClient()
{
}
