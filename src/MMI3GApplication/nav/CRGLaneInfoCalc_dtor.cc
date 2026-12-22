/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN12CRGLaneStageD2Ev=0x082e69f8 _ZN13CRGLaneStage1D1Ev=0x082e6acc _ZTV13CRGLaneStage1=0x0947b134 _ZN16CRGLaneEntryRuleD2Ev=0x082e6df8 _ZN21CRGLaneEntryFinalizerD1Ev=0x082e6f70 _ZTV21CRGLaneEntryFinalizer=0x0947bd58 _ZN23CRGLaneEntryRuleDefaultD2Ev=0x082e6f50 _ZN19CRGLaneEntryDefaultD1Ev=0x082e6ff0 _ZTV19CRGLaneEntryDefault=0x0947bc54 _ZN15CRGLaneExitRuleD2Ev=0x082e6e44 _ZN20CRGLaneExitFinalizerD1Ev=0x082e7090 _ZTV20CRGLaneExitFinalizer=0x0947bec4 _ZN22CRGLaneExitRuleDefaultD2Ev=0x082e7070 _ZN18CRGLaneExitDefaultD1Ev=0x082e7110 _ZTV18CRGLaneExitDefault=0x0947bea4 _ZN19CRGLaneInfoCalcBaseD2Ev=0x082e71a8 _ZN15CRGLaneInfoCalcD1Ev=0x082e81a0 _ZTV15CRGLaneInfoCalc=0x0947b3c4 */
#pragma interface

class CRGLaneStage {
public:
    virtual ~CRGLaneStage();
};

class CRGLaneStage1 : public CRGLaneStage {
public:
    virtual ~CRGLaneStage1();
};

class CRGLaneEntryRule {
public:
    virtual ~CRGLaneEntryRule();
};

class CRGLaneEntryFinalizer : public CRGLaneEntryRule {
public:
    virtual ~CRGLaneEntryFinalizer();
};

class CRGLaneEntryRuleDefault {
public:
    virtual ~CRGLaneEntryRuleDefault();
};

class CRGLaneEntryDefault : public CRGLaneEntryRuleDefault {
public:
    virtual ~CRGLaneEntryDefault();
};

class CRGLaneExitRule {
public:
    virtual ~CRGLaneExitRule();
};

class CRGLaneExitFinalizer : public CRGLaneExitRule {
public:
    virtual ~CRGLaneExitFinalizer();
};

class CRGLaneExitRuleDefault {
public:
    virtual ~CRGLaneExitRuleDefault();
};

class CRGLaneExitDefault : public CRGLaneExitRuleDefault {
public:
    virtual ~CRGLaneExitDefault();
};

class CRGLaneInfoCalcBase {
public:
    virtual ~CRGLaneInfoCalcBase();
};

class CRGLaneInfoCalc : public CRGLaneInfoCalcBase {
public:
    virtual ~CRGLaneInfoCalc();
};

CRGLaneStage1::~CRGLaneStage1()
{
}

CRGLaneEntryFinalizer::~CRGLaneEntryFinalizer()
{
}

CRGLaneEntryDefault::~CRGLaneEntryDefault()
{
}

CRGLaneExitFinalizer::~CRGLaneExitFinalizer()
{
}

CRGLaneExitDefault::~CRGLaneExitDefault()
{
}

CRGLaneInfoCalc::~CRGLaneInfoCalc()
{
}
