/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN15CLinearizerBaseD2Ev=0x08e5b0a8 _ZN11CLinearizerD1Ev=0x08e5b0d8 _ZTV11CLinearizer=0x0986d56c */
#pragma interface

class CLinearizerBase {
public:
    virtual ~CLinearizerBase();

private:
    char m_state[4];
};

class IGrammarVisitor {
public:
    virtual void notify0();
};

class CLinearizer : public CLinearizerBase, public IGrammarVisitor {
public:
    virtual ~CLinearizer();
    virtual void handle0();
    virtual void handle1();
};

CLinearizer::~CLinearizer()
{
}
