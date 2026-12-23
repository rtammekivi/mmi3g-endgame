/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZTV14CPatBranchNode=0x0986d818 _ZTV11CBranchNode=0x0986d970 _ZN11CBranchNodeC1EP15CFufEnvironment=0x08e62754 _ZN11CBranchNodeC2EP15CFufEnvironment=0x08e627b8 _ZN11CBranchNodeD0Ev=0x08e6281c _ZN14CPatBranchNodeC1EP15CFufEnvironment=0x08e61824 _ZN16CConstituentNodeC2EPS_S0_iiP15CFufEnvironment=0x08e62300 _ZN16CConstituentNodeD2Ev=0x08e624e4 _ZN7CHBListIP15CPatternCommandEC1Ev=0x08e6266c _ZN7CHBListIP15CPatternCommandED1Ev=0x08e6272c _ZN7CHBListIP15CPatternCommandEixEi=0x08e5dd64 _ZN15CFeatureTypeRefC1EP12CFeatureNode=0x08e5e69c _ZN15CFeatureTypeRefD1Ev=0x08e5a73c _ZN7CHBListI16SPatternPositionEC1Ev=0x08e614c4 _ZN11CPatternRefC1EP8CPattern=0x08e60a28 _ZN11CPatternRefC1ERKS_=0x08e6153c _ZN16CPatternPathListC1ER11CPatternRef=0x08e647a8 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CConstituentNode.h"

void *operator new(unsigned size) throw();

extern const char sourceFilePatBranchNode[] __asm__("s_0986d864");
extern const char sourceFileBranchNode[] __asm__("s_0986d9c4");

class CPatternPathList {
public:
    CPatternPathList(CPatternRef &pattern);

private:
    int m_0[2];
};

template <> CHBList<CPatternCommand *>::CHBList();
template <> CHBList<CPatternCommand *>::~CHBList();
template <> CPatternCommand *&CHBList<CPatternCommand *>::operator[](int i);
template <> CHBList<SPatternPosition>::CHBList();

SPatternPosition &getLast(CHBList<SPatternPosition> &list) __asm__("FUN_08e615bc");
void removeLast(CHBList<SPatternPosition> &list) __asm__("FUN_08e61348");
void append(CHBList<CConstituentNode *> &list, CConstituentNode *const &node) __asm__("FUN_08e62ac4");
void setPaths(CPatBranchNode *node, CPatternPathList *paths) __asm__("FUN_08e61804");

CPatternRef &CPatternRef::operator=(CPattern *pattern)
{
    if (m_pattern != pattern) {
        if (m_pattern)
            m_pattern->release();
        m_pattern = pattern;
        if (m_pattern)
            m_pattern->addReference();
    }
    return *this;
}

CPatBranchNode::CPatBranchNode(CFufEnvironment *environment) : CBranchNode(environment), m_pattern(0)
{
    setPaths(this, new CPatternPathList(m_pattern));
}

CConstituentNode *CPatBranchNode::next()
{
    if (!m_pattern.get()) {
        if (m_positions.count())
            hbAssertFailed(68, sourceFilePatBranchNode);
        return 0;
    }
    if (m_pattern.get()->findNext()) {
        m_position++;
        return this;
    }
    restore();
    return 0;
}

void CPatBranchNode::restore()
{
    if (!m_positions.count())
        hbAssertFailed(84, sourceFilePatBranchNode);
    m_pattern = getLast(m_positions).m_pattern;
    m_position = getLast(m_positions).m_position;
    removeLast(m_positions);
}

void CPatBranchNode::reset()
{
    while (m_positions.count())
        removeLast(m_positions);
    m_pattern = 0;
}

CBranchNode::CBranchNode(CFufEnvironment *environment)
    : CConstituentNode(0, 0, 0, 0, environment), m_type(CFufEnvironment::instance()->getTopType())
{
}

CBranchNode::~CBranchNode()
{
    for (int i = 0; i < m_commands.count(); i++)
        delete m_commands[i];
}

CConstituentNode *CBranchNode::addChild(CConstituentNode *child)
{
    if (!child)
        hbAssertFailed(64, sourceFileBranchNode);
    child->attach(m_root, this, m_parent, m_level.m_last + 1);
    child->setLevel(m_level.m_last);
    append(m_children, child);
    return child;
}
