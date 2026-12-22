/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV18CRoutingController=0x095da838 _ZN22CRoutingControllerBaseD2Ev=0x08fe6328 _ZN25CRoutingControllerBase364D2Ev=0x08fd1e34 _ZN25CRoutingControllerBase472D2Ev=0x0907f890 _ZN13CRoutingQueueD1Ev=0x0873ac70 _ZN13CRoutingTableD1Ev=0x0873f1ec _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN18CRoutingControllerD0Ev=0x0873ace0 _ZN18CRoutingControllerD1Ev=0x0873ae00 */

class CRoutingControllerRoot0 {
public:
    virtual ~CRoutingControllerRoot0();
    virtual void r0_0();
    virtual void r0_1();
    virtual void r0_2();
    virtual void r0_3();
    virtual void r0_4();
    virtual void r0_5();
    virtual void r0_6();
    virtual void r0_7();

private:
    int m_4[4];
};

class CRoutingControllerRoot20 {
public:
    virtual void r20_0();
    virtual void r20_1();
    virtual void r20_2();
    virtual void r20_3();
    virtual void r20_4();
    virtual void r20_5();

private:
    int m_4[26];
};

class CRoutingControllerRoot128 {
public:
    virtual void r128_0();
    virtual void r128_1();
    virtual void r128_2();
    virtual void r128_3();
    virtual void r128_4();
    virtual void r128_5();
    virtual void r128_6();
    virtual void r128_7();
    virtual void r128_8();
    virtual void r128_9();
    virtual void r128_10();
    virtual void r128_11();
    virtual void r128_12();
    virtual void r128_13();
    virtual void r128_14();
    virtual void r128_15();
    virtual void r128_16();
    virtual void r128_17();
    virtual void r128_18();
    virtual void r128_19();
    virtual void r128_20();
    virtual void r128_21();
    virtual void r128_22();
    virtual void r128_23();
    virtual void r128_24();
    virtual void r128_25();
    virtual void r128_26();

private:
    int m_4[5];
};

class CRoutingControllerRoot152 {
public:
    virtual void r152_0();
    virtual void r152_1();
    virtual void r152_2();
    virtual void r152_3();
    virtual void r152_4();
    virtual void r152_5();
    virtual void r152_6();
    virtual void r152_7();
    virtual void r152_8();
    virtual void r152_9();
    virtual void r152_10();
    virtual void r152_11();
    virtual void r152_12();
    virtual void r152_13();
    virtual void r152_14();
    virtual void r152_15();

private:
    int m_4[3];
};

class CRoutingControllerRoot168 {
public:
    virtual void r168_0();
    virtual void r168_1();
    virtual void r168_2();
    virtual void r168_3();

private:
    int m_4[48];
};

class CRoutingControllerBase : public CRoutingControllerRoot0, public CRoutingControllerRoot20, public CRoutingControllerRoot128, public CRoutingControllerRoot152, public CRoutingControllerRoot168 {
public:
    CRoutingControllerBase();
    virtual ~CRoutingControllerBase();
};

class CRoutingControllerRoot364 {
public:
    virtual void r364_0();
    virtual void r364_1();
    virtual void r364_2();
    virtual void r364_3();
    virtual void r364_4();
    virtual void r364_5();
    virtual void r364_6();
    virtual void r364_7();
    virtual void r364_8();
    virtual void r364_9();
    virtual void r364_10();
    virtual void r364_11();
    virtual void r364_12();
    virtual void r364_13();
    virtual void r364_14();
    virtual void r364_15();

private:
    int m_4[26];
};

class CRoutingControllerBase364 : public CRoutingControllerRoot364 {
public:
    CRoutingControllerBase364();
    ~CRoutingControllerBase364();
};

class CRoutingControllerRoot472 {
public:
    virtual void r472_0();
    virtual void r472_1();
    virtual void r472_2();
    virtual void r472_3();
    virtual void r472_4();
    virtual void r472_5();
    virtual void r472_6();
    virtual void r472_7();

private:
    int m_4[31];
};

class CRoutingControllerBase472 : public CRoutingControllerRoot472 {
public:
    CRoutingControllerBase472();
    ~CRoutingControllerBase472();
};

class CRoutingQueue {
public:
    CRoutingQueue();
    ~CRoutingQueue();

private:
    int m_0[8];
};

class CRoutingTable {
public:
    CRoutingTable();
    ~CRoutingTable();

private:
    int m_0[42];
};

class CHBMemoryStream {
public:
    CHBMemoryStream();
    ~CHBMemoryStream();

private:
    int m_0[6];
};

class CRoutingController : public CRoutingControllerBase, public CRoutingControllerBase364, public CRoutingControllerBase472 {
public:
    CRoutingController();
    virtual void c_0();
    virtual ~CRoutingController();
    void operator delete(void *object) __asm__("FUN_0807e414");

private:
    CRoutingQueue m_600;
    CRoutingTable m_632;
    CHBMemoryStream m_800;
    CHBMemoryStream m_824;
};

CRoutingController::~CRoutingController()
{
}
