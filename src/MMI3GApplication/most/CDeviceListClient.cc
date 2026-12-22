/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV17CDeviceListClient=0x095df950 _ZN21CDeviceListClientBaseD2Ev=0x09041644 _ZN22CDeviceListClientBase4D2Ev=0x08de84dc _ZN23CDeviceListClientBase20D2Ev=0x080857fc _ZN15CDeviceListLockD1Ev=0x0808588c _ZN16CDeviceListQueueD1Ev=0x08094ab4 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN17CDeviceListClientD0Ev=0x08749c00 _ZdaPv=0x0807e79c */

class CDeviceListClientRoot0 {
public:
    virtual ~CDeviceListClientRoot0();
    virtual void r0_0();
    virtual void r0_1();
    virtual void r0_2();
    virtual void r0_3();
    virtual void r0_4();
    virtual void r0_5();
    virtual void r0_6();
    virtual void r0_7();
    virtual void r0_8();
    virtual void r0_9();
    virtual void r0_10();
    virtual void r0_11();
    virtual void r0_12();
    virtual void r0_13();
    virtual void r0_14();
    virtual void r0_15();
    virtual void r0_16();
    virtual void r0_17();
    virtual void r0_18();
    virtual void r0_19();
    virtual void r0_20();
    virtual void r0_21();
    virtual void r0_22();
    virtual void r0_23();
    virtual void r0_24();
    virtual void r0_25();
    virtual void r0_26();
    virtual void r0_27();
    virtual void r0_28();
};

class CDeviceListClientBase : public CDeviceListClientRoot0 {
public:
    CDeviceListClientBase();
    virtual ~CDeviceListClientBase();
};

class CDeviceListClientRoot4 {
public:
    virtual void r4_0();
    virtual void r4_1();
    virtual void r4_2();

private:
    int m_4[3];
};

class CDeviceListClientBase4 : public CDeviceListClientRoot4 {
public:
    CDeviceListClientBase4();
    ~CDeviceListClientBase4();
};

class CDeviceListClientRoot20 {
public:
    virtual void r20_0();
    virtual void r20_1();
    virtual void r20_2();
    virtual void r20_3();

private:
    int m_4[4];
};

class CDeviceListClientBase20 : public CDeviceListClientRoot20 {
public:
    CDeviceListClientBase20();
    ~CDeviceListClientBase20();
};

class CDeviceListLock {
public:
    CDeviceListLock();
    ~CDeviceListLock();

private:
    int m_0[4];
};

class CDeviceListQueue {
public:
    CDeviceListQueue();
    ~CDeviceListQueue();

private:
    int m_0;
};

class CHBMemoryStream {
public:
    CHBMemoryStream();
    ~CHBMemoryStream();

private:
    int m_0[6];
};

class CDeviceListClient : public CDeviceListClientBase, public CDeviceListClientBase4, public CDeviceListClientBase20 {
public:
    CDeviceListClient();
    virtual void c_0();
    virtual ~CDeviceListClient();
    void operator delete(void *object) __asm__("FUN_0807e414");

private:
    char *m_40;
    char m_44[4];
    int m_48;
    char m_52[8];
    CDeviceListLock m_60;
    CDeviceListQueue m_76;
    char m_80[32];
    CHBMemoryStream m_112;
    CDeviceListQueue m_136;
};

CDeviceListClient::~CDeviceListClient()
{
    if (m_40) {
        delete[] m_40;
        m_40 = 0;
    }
    m_48 = 0;
}
