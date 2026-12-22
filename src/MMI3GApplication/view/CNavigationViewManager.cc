/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN22CNavigationViewManagerC1Eiiiii=0x08758940 _ZTV22CNavigationViewManager=0x095e2b2c _ZN26CNavigationViewManagerBaseC2Eiiiii=0x09006670 _ZN16CNavigationView1C1Ev=0x08755728 _ZN16CNavigationView2C1Ev=0x08755a6c _ZN16CNavigationView3C1Ev=0x08755d00 _ZN16CNavigationView4C1Ev=0x08755ff4 _ZN16CNavigationView5C1Ev=0x08756184 _ZN16CNavigationView6C1Ev=0x08756370 _ZN16CNavigationView7C1Ev=0x08756530 _ZN16CNavigationView8C1Ev=0x087566d8 _ZN16CNavigationView9C1Ev=0x087569a4 _ZN17CNavigationView10C1Ev=0x08756b70 _ZN17CNavigationView11C1Ev=0x08756d74 _ZN17CNavigationView12C1Ev=0x08757084 _ZN17CNavigationView13C1Ev=0x087571fc _ZN17CNavigationView14C1Ev=0x08757368 _ZN17CNavigationView15C1Ev=0x087574e0 _ZN17CNavigationView16C1Ev=0x08757698 _ZN17CNavigationView17C1Ev=0x08757950 _ZN17CNavigationView18C1Ev=0x0875873c _ZN17CNavigationView19C1Ev=0x08758538 */

class CNavigationView1 {
public:
    CNavigationView1();
    ~CNavigationView1();

private:
    int m_0[118];
};

class CNavigationView2 {
public:
    CNavigationView2();
    ~CNavigationView2();

private:
    int m_0[95];
};

class CNavigationView3 {
public:
    CNavigationView3();
    ~CNavigationView3();

private:
    int m_0[101];
};

class CNavigationView4 {
public:
    CNavigationView4();
    ~CNavigationView4();

private:
    int m_0[69];
};

class CNavigationView5 {
public:
    CNavigationView5();
    ~CNavigationView5();

private:
    int m_0[101];
};

class CNavigationView6 {
public:
    CNavigationView6();
    ~CNavigationView6();

private:
    int m_0[95];
};

class CNavigationView7 {
public:
    CNavigationView7();
    ~CNavigationView7();

private:
    int m_0[81];
};

class CNavigationView8 {
public:
    CNavigationView8();
    ~CNavigationView8();

private:
    int m_0[141];
};

class CNavigationView9 {
public:
    CNavigationView9();
    ~CNavigationView9();

private:
    int m_0[95];
};

class CNavigationView10 {
public:
    CNavigationView10();
    ~CNavigationView10();

private:
    int m_0[101];
};

class CNavigationView11 {
public:
    CNavigationView11();
    ~CNavigationView11();

private:
    int m_0[119];
};

class CNavigationView12 {
public:
    CNavigationView12();
    ~CNavigationView12();

private:
    int m_0[89];
};

class CNavigationView13 {
public:
    CNavigationView13();
    ~CNavigationView13();

private:
    int m_0[89];
};

class CNavigationView14 {
public:
    CNavigationView14();
    ~CNavigationView14();

private:
    int m_0[89];
};

class CNavigationView15 {
public:
    CNavigationView15();
    ~CNavigationView15();

private:
    int m_0[95];
};

class CNavigationView16 {
public:
    CNavigationView16();
    ~CNavigationView16();

private:
    int m_0[101];
};

class CNavigationView17 {
public:
    CNavigationView17();
    ~CNavigationView17();

private:
    int m_0[124];
};

class CNavigationView18 {
public:
    CNavigationView18();
    ~CNavigationView18();

private:
    int m_0[151];
};

class CNavigationView19 {
public:
    CNavigationView19();
    ~CNavigationView19();

private:
    int m_0[151];
};

class CNavigationViewManagerBase {
public:
    CNavigationViewManagerBase(int mode, int parent, int context, int flags, int kind);
    ~CNavigationViewManagerBase();
    virtual void v0();

private:
    int m_4[2077];
};

class CNavigationViewManager : public CNavigationViewManagerBase {
public:
    CNavigationViewManager(int mode, int parent, int context, int flags, int passive);
    virtual void v0();

private:
    void registerViews(int mode, int passive) __asm__("FUN_08757cd8");

    CNavigationView1 m_8312;
    CNavigationView2 m_8784;
    CNavigationView3 m_9164;
    CNavigationView4 m_9568;
    CNavigationView5 m_9844;
    CNavigationView6 m_10248;
    CNavigationView7 m_10628;
    CNavigationView8 m_10952;
    CNavigationView9 m_11516;
    CNavigationView10 m_11896;
    CNavigationView11 m_12300;
    CNavigationView12 m_12776;
    CNavigationView13 m_13132;
    CNavigationView14 m_13488;
    CNavigationView15 m_13844;
    CNavigationView16 m_14224;
    CNavigationView17 m_14628;
    CNavigationView18 m_15124;
    CNavigationView19 m_15728;
};

CNavigationViewManager::CNavigationViewManager(int mode, int parent, int context, int flags, int passive)
    : CNavigationViewManagerBase(mode, parent, context, flags, 1)
{
    registerViews(mode, passive);
}
