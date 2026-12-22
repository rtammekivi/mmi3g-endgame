/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN22CRGRPEStateMachineBaseD2Ev=0x082bc788 _ZN18CRGRPEStateMachineD1Ev=0x082eaf30 _ZTV18CRGRPEStateMachine=0x0947b828 _ZN15CRGRPEStateListD1Ev=0x082eae10 */
#pragma interface

class CRGRPEStateMachineBase {
public:
    virtual ~CRGRPEStateMachineBase();

private:
    char m_state[4];
};

class CRGRPEStateList {
public:
    ~CRGRPEStateList();

private:
    int m_first;
};

class CRGRPEStateMachine : public CRGRPEStateMachineBase {
public:
    virtual ~CRGRPEStateMachine();

private:
    CRGRPEStateList m_states;
};

CRGRPEStateMachine::~CRGRPEStateMachine()
{
}
