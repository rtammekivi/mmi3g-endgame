/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZN14CPatBranchNodeC1EP15CFufEnvironment=0x08e61824 _ZN17CConstituentLevelD1Ev=0x081135f0 _ZN16CConstituentPathC1EiP14SGrammarTablesP15CFufEnvironment=0x08e61d68 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CConstituentNode.h"

void *operator new(unsigned size) throw();
void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
CConstituentLevel getLevel(CConstituentNode *node) __asm__("FUN_08e61ee8");

extern const char sourceFileExtGrammar[] __asm__("s_0986d8e4");
extern const char textInterruptFail[] __asm__("s_0986d8f0");

struct SGrammarTables {
    int m_0[14];
};

class CConstituentPath : public CConstituentNode {
public:
    CConstituentPath(int rule, SGrammarTables *tables, CFufEnvironment *environment);
    virtual CHBString describe() const;

private:
    int m_56[6];
};

struct SGrammarState {
    static SGrammarState *instance() __asm__("FUN_08e72610");

    int m_0[15];
    int m_isInterrupted;
};

class CExtGrammar {
public:
    int addRule(int kind, int rule) __asm__("FUN_08e61f1c");

private:
    int m_0;
    SGrammarTables m_tables;
    CBranchNode *m_node;
};

int CExtGrammar::addRule(int kind, int rule)
{
    if (SGrammarState::instance()->m_isInterrupted)
        hbFatal(40, sourceFileExtGrammar, textInterruptFail);
    if (!m_node)
        hbAssertFailed(42, sourceFileExtGrammar);
    CConstituentNode *path = new CConstituentPath(rule, &m_tables, (CFufEnvironment *)this);
    m_node->addChild(path);
    CPatBranchNode *branch = new CPatBranchNode((CFufEnvironment *)this);
    path->adopt(branch);
    {
        CConstituentLevel level = getLevel(branch);
        path->setLevel(level.m_last);
    }
    {
        CConstituentLevel level = getLevel(branch);
        m_node->setLevel(level.m_last);
    }
    return 1;
}
