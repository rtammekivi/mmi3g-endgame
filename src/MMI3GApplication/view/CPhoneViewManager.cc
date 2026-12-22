/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CPhoneViewManagerC1Eiiiii=0x08761474 _ZTV17CPhoneViewManager=0x095e45a8 _ZN21CPhoneViewManagerBaseC2Eiiiii=0x0808fc4c _ZN11CPhoneView1C1Ev=0x0875d548 _ZN11CPhoneView2C1Ev=0x0875d72c _ZN11CPhoneView3C1Ev=0x0875da74 _ZN11CPhoneView4C1Ev=0x0875df10 _ZN11CPhoneView5C1Ev=0x0875e0f8 _ZN11CPhoneView6C1Ev=0x0875e48c _ZN11CPhoneView7C1Ev=0x0875e76c _ZN11CPhoneView8C1Ev=0x0875e9dc _ZN11CPhoneView9C1Ev=0x0875ebb0 _ZN12CPhoneView10C1Ev=0x0875eebc _ZN12CPhoneView11C1Ev=0x0875f2fc _ZN12CPhoneView12C1Ev=0x0875f760 _ZN12CPhoneView13C1Ev=0x0875f9a4 _ZN12CPhoneView14C1Ev=0x0875fdf8 _ZN12CPhoneView15C1Ev=0x087600d0 _ZN12CPhoneView16C1Ev=0x087605f8 _ZN12CPhoneView17C1Ev=0x08760b04 _ZN12CPhoneView18C1Ev=0x08760cfc _ZN12CPhoneView19C1Ev=0x08761014 */

class CPhoneView1 {
public:
    CPhoneView1();
    ~CPhoneView1();

private:
    int m_0[112];
};

class CPhoneView2 {
public:
    CPhoneView2();
    ~CPhoneView2();

private:
    int m_0[112];
};

class CPhoneView3 {
public:
    CPhoneView3();
    ~CPhoneView3();

private:
    int m_0[154];
};

class CPhoneView4 {
public:
    CPhoneView4();
    ~CPhoneView4();

private:
    int m_0[89];
};

class CPhoneView5 {
public:
    CPhoneView5();
    ~CPhoneView5();

private:
    int m_0[119];
};

class CPhoneView6 {
public:
    CPhoneView6();
    ~CPhoneView6();

private:
    int m_0[113];
};

class CPhoneView7 {
public:
    CPhoneView7();
    ~CPhoneView7();

private:
    int m_0[107];
};

class CPhoneView8 {
public:
    CPhoneView8();
    ~CPhoneView8();

private:
    int m_0[95];
};

class CPhoneView9 {
public:
    CPhoneView9();
    ~CPhoneView9();

private:
    int m_0[107];
};

class CPhoneView10 {
public:
    CPhoneView10();
    ~CPhoneView10();

private:
    int m_0[136];
};

class CPhoneView11 {
public:
    CPhoneView11();
    ~CPhoneView11();

private:
    int m_0[130];
};

class CPhoneView12 {
public:
    CPhoneView12();
    ~CPhoneView12();

private:
    int m_0[101];
};

class CPhoneView13 {
public:
    CPhoneView13();
    ~CPhoneView13();

private:
    int m_0[161];
};

class CPhoneView14 {
public:
    CPhoneView14();
    ~CPhoneView14();

private:
    int m_0[147];
};

class CPhoneView15 {
public:
    CPhoneView15();
    ~CPhoneView15();

private:
    int m_0[155];
};

class CPhoneView16 {
public:
    CPhoneView16();
    ~CPhoneView16();

private:
    int m_0[149];
};

class CPhoneView17 {
public:
    CPhoneView17();
    ~CPhoneView17();

private:
    int m_0[101];
};

class CPhoneView18 {
public:
    CPhoneView18();
    ~CPhoneView18();

private:
    int m_0[119];
};

class CPhoneView19 {
public:
    CPhoneView19();
    ~CPhoneView19();

private:
    int m_0[100];
};

class CPhoneViewManagerBase {
public:
    CPhoneViewManagerBase(int mode, int parent, int context, int flags, int passive);
    ~CPhoneViewManagerBase();
    virtual void v0();

private:
    int m_4[45];
};

class CPhoneViewManager : public CPhoneViewManagerBase {
public:
    CPhoneViewManager(int mode, int parent, int context, int flags, int passive);
    virtual void v0();

private:
    void registerViews(int mode, int passive) __asm__("FUN_08761360");

    CPhoneView1 m_184;
    CPhoneView2 m_632;
    CPhoneView3 m_1080;
    CPhoneView4 m_1696;
    CPhoneView5 m_2052;
    CPhoneView6 m_2528;
    CPhoneView7 m_2980;
    CPhoneView8 m_3408;
    CPhoneView9 m_3788;
    CPhoneView10 m_4216;
    CPhoneView11 m_4760;
    CPhoneView12 m_5280;
    CPhoneView13 m_5684;
    CPhoneView14 m_6328;
    CPhoneView15 m_6916;
    CPhoneView16 m_7536;
    CPhoneView17 m_8132;
    CPhoneView18 m_8536;
    CPhoneView19 m_9012;
};

CPhoneViewManager::CPhoneViewManager(int mode, int parent, int context, int flags, int passive)
    : CPhoneViewManagerBase(mode, parent, context, flags, passive)
{
    registerViews(mode, passive);
}
