/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN12CRGRPE_stateD2Ev=0x082e99f0 _ZN31CRGRPE_state_Wait4StartGuidanceD1Ev=0x082e9694 _ZTV31CRGRPE_state_Wait4StartGuidance=0x0947b558 _ZN17CRGRPE_state_initD1Ev=0x082e9868 _ZTV17CRGRPE_state_init=0x0947b608 _ZN26CRGRPE_state_MatchPositionD1Ev=0x082f0b74 _ZTV26CRGRPE_state_MatchPosition=0x0947c068 _ZN23CRGRPE_state_StartScoutD1Ev=0x082f0ce8 _ZTV23CRGRPE_state_StartScout=0x0947c110 _ZN31CRGRPE_state_Check4FullScoutNetD1Ev=0x082f0eb8 _ZTV31CRGRPE_state_Check4FullScoutNet=0x0947c1dc _ZN32CRGRPE_state_StartMultiDestScoutD1Ev=0x082f1040 _ZTV32CRGRPE_state_StartMultiDestScout=0x0947c2b8 _ZN29CRGRPE_state_LoadFullScoutNetD1Ev=0x082f1198 _ZTV29CRGRPE_state_LoadFullScoutNet=0x0947c368 _ZN25CRGRPE_state_LoadCorridorD1Ev=0x082f133c _ZTV25CRGRPE_state_LoadCorridor=0x0947c42c _ZN22CRGRPE_state_SatisfiedD1Ev=0x082f14e0 _ZTV22CRGRPE_state_Satisfied=0x0947c4e8 */
#pragma interface

class CRGRPE_state {
public:
    virtual ~CRGRPE_state();
};

class CRGRPE_state_Wait4StartGuidance : public CRGRPE_state {
public:
    virtual ~CRGRPE_state_Wait4StartGuidance();
};

class CRGRPE_state_init : public CRGRPE_state {
public:
    virtual ~CRGRPE_state_init();
};

class CRGRPE_state_MatchPosition : public CRGRPE_state {
public:
    virtual ~CRGRPE_state_MatchPosition();
};

class CRGRPE_state_StartScout : public CRGRPE_state {
public:
    virtual ~CRGRPE_state_StartScout();
};

class CRGRPE_state_Check4FullScoutNet : public CRGRPE_state {
public:
    virtual ~CRGRPE_state_Check4FullScoutNet();
};

class CRGRPE_state_StartMultiDestScout : public CRGRPE_state {
public:
    virtual ~CRGRPE_state_StartMultiDestScout();
};

class CRGRPE_state_LoadFullScoutNet : public CRGRPE_state {
public:
    virtual ~CRGRPE_state_LoadFullScoutNet();
};

class CRGRPE_state_LoadCorridor : public CRGRPE_state {
public:
    virtual ~CRGRPE_state_LoadCorridor();
};

class CRGRPE_state_Satisfied : public CRGRPE_state {
public:
    virtual ~CRGRPE_state_Satisfied();
};

CRGRPE_state_Wait4StartGuidance::~CRGRPE_state_Wait4StartGuidance()
{
}

CRGRPE_state_init::~CRGRPE_state_init()
{
}

CRGRPE_state_MatchPosition::~CRGRPE_state_MatchPosition()
{
}

CRGRPE_state_StartScout::~CRGRPE_state_StartScout()
{
}

CRGRPE_state_Check4FullScoutNet::~CRGRPE_state_Check4FullScoutNet()
{
}

CRGRPE_state_StartMultiDestScout::~CRGRPE_state_StartMultiDestScout()
{
}

CRGRPE_state_LoadFullScoutNet::~CRGRPE_state_LoadFullScoutNet()
{
}

CRGRPE_state_LoadCorridor::~CRGRPE_state_LoadCorridor()
{
}

CRGRPE_state_Satisfied::~CRGRPE_state_Satisfied()
{
}
