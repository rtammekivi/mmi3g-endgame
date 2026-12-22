/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV9CMenuView=0x095e46f8 _ZN13CMenuViewBaseD2Ev=0x08186ef0 _ZN11CTextBufferD1Ev=0x0809b908 _ZN10CStateListD1Ev=0x0809cfb4 _ZN11CInputFieldD1Ev=0x08c57098 _ZN9CMenuViewD0Ev=0x08762a90 */

class CViewContext {
public:
    static CViewContext *current() __asm__("FUN_08c59114");
    void release(int handle) __asm__("FUN_08c59a58");
};

class CMenuViewRoot0 {
public:
    virtual ~CMenuViewRoot0();
    virtual void r0_0();

protected:
    int m_4[33];
    int m_136;
    int m_140[71];
};

class CMenuViewBase : public CMenuViewRoot0 {
public:
    CMenuViewBase();
    virtual ~CMenuViewBase();
};

class CTextBuffer {
public:
    CTextBuffer();
    ~CTextBuffer();

private:
    int m_0;
};

class CStateList {
public:
    CStateList();
    ~CStateList();

private:
    int m_0[6];
};

class CInputField {
public:
    CInputField();
    ~CInputField();

private:
    int m_0[12];
};

class CMenuView : public CMenuViewBase {
public:
    CMenuView();
    virtual void c_0();
    virtual ~CMenuView();
    void operator delete(void *object) __asm__("FUN_0807e414");

private:
    CTextBuffer m_424;
    char m_428[64];
    CStateList m_492;
    CStateList m_516;
    CStateList m_540;
    CStateList m_564;
    CStateList m_588;
    CStateList m_612;
    CInputField m_636;
    CStateList m_684;
};

CMenuView::~CMenuView()
{
    CViewContext::current()->release(m_136);
}
