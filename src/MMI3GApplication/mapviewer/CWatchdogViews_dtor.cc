/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN24CMapWatchdogListenerBaseD2Ev=0x08d5bfe4 _ZN20CMapWatchdogListenerD1Ev=0x08557174 _ZTV20CMapWatchdogListener=0x0955b6c0 _ZN20CMapPresentationBaseD2Ev=0x08d45134 _ZN16CMapPresentationD1Ev=0x08557688 _ZTV16CMapPresentation=0x0955b728 */
#pragma interface

class CMapWatchdogListenerBase {
public:
    virtual ~CMapWatchdogListenerBase();

private:
    char m_state[104];
};

class IWatchdogEvents {
public:
    virtual void notify0();
};

class CMapPresentationBase {
public:
    virtual ~CMapPresentationBase();

private:
    char m_state[612];
};

class IMapPresentation1 {
public:
    virtual void notify0();
    virtual void notify1();

private:
    char m_state[16];
};

class IMapPresentation2 {
public:
    virtual void notify0();
    virtual void notify1();
    virtual void notify2();

private:
    char m_state[12];
};

class IMapPresentation3 {
public:
    virtual void notify0();
    virtual void notify1();
    virtual void notify2();
};

class IMapPresentation4 {
public:
    virtual void notify0();
    virtual void notify1();
    virtual void notify2();
};

class IMapPresentation5 {
public:
    virtual void notify0();
    virtual void notify1();
    virtual void notify2();
    virtual void notify3();
    virtual void notify4();
    virtual void notify5();
    virtual void notify6();
    virtual void notify7();
    virtual void notify8();
};

class IMapPresentation6 {
public:
    virtual void notify0();
};

class IMapPresentation7 {
public:
    virtual void notify0();
};

class CMapWatchdogListener : public CMapWatchdogListenerBase, public IWatchdogEvents {
public:
    virtual ~CMapWatchdogListener();
    virtual void handle0();
    virtual void handle1();
    virtual void handle2();
    virtual void handle3();
    virtual void handle4();
    virtual void handle5();
    virtual void handle6();
    virtual void handle7();
    virtual void handle8();
    virtual void handle9();
    virtual void handle10();
    virtual void handle11();
    virtual void handle12();
    virtual void handle13();
    virtual void handle14();
    virtual void handle15();
    virtual void handle16();
    virtual void handle17();
};

class CMapPresentation : public CMapPresentationBase, public IMapPresentation1, public IMapPresentation2, public IMapPresentation3, public IMapPresentation4, public IMapPresentation5, public IMapPresentation6, public IMapPresentation7 {
public:
    virtual ~CMapPresentation();
    virtual void handle0();
    virtual void handle1();
    virtual void handle2();
    virtual void handle3();
    virtual void handle4();
    virtual void handle5();
    virtual void handle6();
    virtual void handle7();
    virtual void handle8();
    virtual void handle9();
    virtual void handle10();
    virtual void handle11();
    virtual void handle12();
    virtual void handle13();
    virtual void handle14();
    virtual void handle15();
    virtual void handle16();
    virtual void handle17();
    virtual void handle18();
    virtual void handle19();
    virtual void handle20();
    virtual void handle21();
    virtual void handle22();
    virtual void handle23();
    virtual void handle24();
    virtual void handle25();
    virtual void handle26();
    virtual void handle27();
    virtual void handle28();
    virtual void handle29();
    virtual void handle30();
    virtual void handle31();
    virtual void handle32();
    virtual void handle33();
    virtual void handle34();
    virtual void handle35();
    virtual void handle36();
    virtual void handle37();
    virtual void handle38();
    virtual void handle39();
    virtual void handle40();
    virtual void handle41();
    virtual void handle42();
    virtual void handle43();
    virtual void handle44();
    virtual void handle45();
    virtual void handle46();
    virtual void handle47();
    virtual void handle48();
    virtual void handle49();
    virtual void handle50();
    virtual void handle51();
    virtual void handle52();
    virtual void handle53();
    virtual void handle54();
    virtual void handle55();
    virtual void handle56();
    virtual void handle57();
    virtual void handle58();
    virtual void handle59();
    virtual void handle60();
    virtual void handle61();
    virtual void handle62();
    virtual void handle63();
    virtual void handle64();
    virtual void handle65();
    virtual void handle66();
    virtual void handle67();
    virtual void handle68();
    virtual void handle69();
    virtual void handle70();
    virtual void handle71();
    virtual void handle72();
    virtual void handle73();
    virtual void handle74();
    virtual void handle75();
    virtual void handle76();
    virtual void handle77();
    virtual void handle78();
    virtual void handle79();
    virtual void handle80();
    virtual void handle81();
    virtual void handle82();
    virtual void handle83();
    virtual void handle84();
    virtual void handle85();
    virtual void handle86();
    virtual void handle87();
    virtual void handle88();
    virtual void handle89();
    virtual void handle90();
    virtual void handle91();
    virtual void handle92();
    virtual void handle93();
    virtual void handle94();
    virtual void handle95();
    virtual void handle96();
    virtual void handle97();
    virtual void handle98();
    virtual void handle99();
    virtual void handle100();
    virtual void handle101();
    virtual void handle102();
    virtual void handle103();
    virtual void handle104();
    virtual void handle105();
    virtual void handle106();
    virtual void handle107();
    virtual void handle108();
    virtual void handle109();
    virtual void handle110();
    virtual void handle111();
    virtual void handle112();
    virtual void handle113();
    virtual void handle114();
    virtual void handle115();
    virtual void handle116();
    virtual void handle117();
    virtual void handle118();
    virtual void handle119();
    virtual void handle120();
    virtual void handle121();
};

CMapWatchdogListener::~CMapWatchdogListener()
{
}

CMapPresentation::~CMapPresentation()
{
}
