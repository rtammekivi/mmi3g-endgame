/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZGVZ15createScoutListPKcE4snow=0x09c41d28 _ZGVZ15createScoutListPKcE4toll=0x09c41d38 _ZGVZ15createScoutListPKcE4ways=0x09c41d08 _ZGVZ15createScoutListPKcE5ferry=0x09c41d50 _ZGVZ15createScoutListPKcE6closed=0x09c41d18 _ZGVZ15createScoutListPKcE6tunnel=0x09c41d40 _ZGVZ15createScoutListPKcE7unpaved=0x09c41d30 _ZGVZ15createScoutListPKcE8carTrain=0x09c41d48 _ZGVZ15createScoutListPKcE8motorway=0x09c41d58 _ZGVZ15createScoutListPKcE8seasonal=0x09c41d20 _ZGVZ15createScoutListPKcE9viewpoint=0x09c41d10 _ZN10CFerryRuleC1Ev=0x0823b664 _ZN10CFerryRuleD1Ev=0x0823b67c _ZN11CClosedRuleC1Ev=0x0823b980 _ZN11CClosedRuleD1Ev=0x0823b998 _ZN11CTunnelRuleC1Ev=0x0823b764 _ZN11CTunnelRuleD1Ev=0x0823b77c _ZN12CUnpavedRuleC1Ev=0x0823b864 _ZN12CUnpavedRuleD1Ev=0x0823b87c _ZN13CCarTrainRuleC1Ev=0x0823b6e4 _ZN13CCarTrainRuleD1Ev=0x0823b6fc _ZN13CMotorwayRuleC1Ev=0x0823b5e4 _ZN13CMotorwayRuleD1Ev=0x0823b5fc _ZN13CScoutWayListC1Ev=0x0823a90c _ZN13CSeasonalRuleC1Ev=0x0823a560 _ZN13CSeasonalRuleD1Ev=0x0823a578 _ZN14CViewpointRuleC1Ev=0x0823ba00 _ZN14CViewpointRuleD1Ev=0x0823ba18 _ZN9CSnowRuleC1Ev=0x0823b8e4 _ZN9CSnowRuleD1Ev=0x0823b8fc _ZN9CTollRuleC1Ev=0x0823b7e4 _ZN9CTollRuleD1Ev=0x0823b7fc _ZZ15createScoutListPKcE4snow=0x09c41d78 _ZZ15createScoutListPKcE4toll=0x09c41d70 _ZZ15createScoutListPKcE4ways=0x09c41d8c _ZZ15createScoutListPKcE5ferry=0x09c41d64 _ZZ15createScoutListPKcE6closed=0x09c41d80 _ZZ15createScoutListPKcE6tunnel=0x09c41d6c _ZZ15createScoutListPKcE7unpaved=0x09c41d74 _ZZ15createScoutListPKcE8carTrain=0x09c41d68 _ZZ15createScoutListPKcE8motorway=0x09c41d60 _ZZ15createScoutListPKcE8seasonal=0x09c41d7c _ZZ15createScoutListPKcE9viewpoint=0x09c41d84 __tcf_0=0x0823b648 __tcf_1=0x0823b6c8 __tcf_2=0x0823b748 __tcf_3=0x0823b7c8 __tcf_4=0x0823b848 __tcf_5=0x0823b8c8 __tcf_6=0x0823b948 __tcf_7=0x0823b964 __tcf_8=0x0823b9e4 __tcf_9=0x0823ba64 atexit=0x0804bfac */
#pragma interface

class IScoutRule {
public:
    virtual ~IScoutRule();
};

class CMotorwayRule : public IScoutRule {
public:
    CMotorwayRule();
    ~CMotorwayRule();
};

class CFerryRule : public IScoutRule {
public:
    CFerryRule();
    ~CFerryRule();
};

class CCarTrainRule : public IScoutRule {
public:
    CCarTrainRule();
    ~CCarTrainRule();
};

class CTunnelRule : public IScoutRule {
public:
    CTunnelRule();
    ~CTunnelRule();
};

class CTollRule : public IScoutRule {
public:
    CTollRule();
    ~CTollRule();
};

class CUnpavedRule : public IScoutRule {
public:
    CUnpavedRule();
    ~CUnpavedRule();
};

class CSnowRule : public IScoutRule {
public:
    CSnowRule();
    ~CSnowRule();
};

class CSeasonalRule : public IScoutRule {
public:
    CSeasonalRule();
    ~CSeasonalRule();
};

class CClosedRule : public IScoutRule {
public:
    CClosedRule();
    ~CClosedRule();
};

class CViewpointRule : public IScoutRule {
public:
    CViewpointRule();
    ~CViewpointRule();
};

class CScoutWayList {
public:
    CScoutWayList();
    int readRules(const char *text) __asm__("FUN_0823a954");

private:
    int m_values[70];
};

extern IScoutRule *motorwayRule __asm__("d_09a32abc");
extern IScoutRule *ferryRule __asm__("d_09a32ab8");
extern IScoutRule *carTrainRule __asm__("d_09a32ab4");
extern IScoutRule *tunnelRule __asm__("d_09a32ab0");
extern IScoutRule *tollRule __asm__("d_09a32aac");
extern IScoutRule *unpavedRule __asm__("d_09a32aa8");
extern IScoutRule *snowRule __asm__("d_09a32aa4");
extern IScoutRule *seasonalRule __asm__("d_09a32aa0");
extern IScoutRule *closedRule __asm__("d_09a32a9c");
extern IScoutRule *viewpointRule __asm__("d_09a32a98");
extern CScoutWayList *scoutWayList __asm__("d_09a32a94");
extern short scoutRuleCount __asm__("d_09c41d04");

int createScoutList(const char *text) __asm__("FUN_0823ba80");

int createScoutList(const char *text)
{
    static CMotorwayRule motorway;
    static CFerryRule ferry;
    static CCarTrainRule carTrain;
    static CTunnelRule tunnel;
    static CTollRule toll;
    static CUnpavedRule unpaved;
    static CSnowRule snow;
    static CSeasonalRule seasonal;
    static CClosedRule closed;
    static CViewpointRule viewpoint;
    static CScoutWayList ways;
    motorwayRule = &motorway;
    ferryRule = &ferry;
    carTrainRule = &carTrain;
    tunnelRule = &tunnel;
    tollRule = &toll;
    unpavedRule = &unpaved;
    snowRule = &snow;
    seasonalRule = &seasonal;
    closedRule = &closed;
    viewpointRule = &viewpoint;
    scoutWayList = &ways;
    scoutRuleCount = 0;
    return ways.readRules(text);
}
