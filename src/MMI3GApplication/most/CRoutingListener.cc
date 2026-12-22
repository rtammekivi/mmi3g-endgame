/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV16CRoutingListener=0x095da01c _ZN20CRoutingListenerBaseD2Ev=0x080753b4 _ZN22CRoutingListenerBase20D2Ev=0x08c55ed0 _ZN23CRoutingListenerBase128D2Ev=0x08182f1c _ZN16CRoutingListenerD0Ev=0x08739bbc */

class CRoutingListenerRoot128;

class CRegistry {
public:
    void remove(CRoutingListenerRoot128 *listener) __asm__("FUN_0808fecc");
};

class CRoutingListenerRoot0 {
public:
    virtual ~CRoutingListenerRoot0();

private:
    int m_4[4];
};

class CRoutingListenerBase : public CRoutingListenerRoot0 {
public:
    CRoutingListenerBase();
    virtual ~CRoutingListenerBase();
};

class CRoutingListenerRoot20 {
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

class CRoutingListenerBase20 : public CRoutingListenerRoot20 {
public:
    CRoutingListenerBase20();
    ~CRoutingListenerBase20();
};

class CRoutingListenerRoot128 {
public:
    virtual void r128_0();
    virtual void r128_1();
    virtual void r128_2();
    virtual void r128_3();
    virtual void r128_4();
    virtual void r128_5();
};

class CRoutingListenerBase128 : public CRoutingListenerRoot128 {
public:
    CRoutingListenerBase128();
    ~CRoutingListenerBase128();
};

class CRoutingListener : public CRoutingListenerBase, public CRoutingListenerBase20, public CRoutingListenerBase128 {
public:
    CRoutingListener();
    virtual void c_0();
    virtual ~CRoutingListener();
    void operator delete(void *object) __asm__("FUN_0807e414");

private:
    char m_132[12];
    CRegistry *m_144;
};

CRoutingListener::~CRoutingListener()
{
    CRoutingListener *listener = this;
    m_144->remove(listener);
}
