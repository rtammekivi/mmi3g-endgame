/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV14CPanelTextView=0x095e1040 _ZN18CPanelTextViewBaseD2Ev=0x080ab768 _ZN10CStateListD1Ev=0x0809cfb4 _ZN11CTextBufferD1Ev=0x0809b908 _ZN14CPanelTextViewD1Ev=0x0874d5fc */

class CPanelTextViewRoot0 {
public:
    virtual ~CPanelTextViewRoot0();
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

private:
    int m_4[34];
};

class CPanelTextViewRoot140 {
public:
    virtual void r140_0();
    virtual void r140_1();
    virtual void r140_2();
    virtual void r140_3();

private:
    int m_4[53];
};

class CPanelTextViewBase : public CPanelTextViewRoot0, public CPanelTextViewRoot140 {
public:
    CPanelTextViewBase();
    virtual ~CPanelTextViewBase();
};

class CStateList {
public:
    CStateList();
    ~CStateList();

private:
    int m_0[6];
};

class CTextBuffer {
public:
    CTextBuffer();
    ~CTextBuffer();

private:
    int m_0;
};

class CPanelTextView : public CPanelTextViewBase {
public:
    CPanelTextView();
    virtual void c_0();
    virtual ~CPanelTextView();
    void operator delete(void *object) __asm__("FUN_0807e414");

private:
    CStateList m_356;
    CTextBuffer m_380;
};

CPanelTextView::~CPanelTextView()
{
}
