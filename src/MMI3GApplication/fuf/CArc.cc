/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN4CArcD1Ev=0x08e732cc _ZN4CArcD0Ev=0x08e73338 _ZN4CArcC1EPK9CHBStringP10CFufObject=0x08e7326c _ZN8CFufNodeC2Ev=0x08e5c0e4 _ZN8CFufNodeD2Ev=0x08e72088 _ZN8CArcListC1Ev=0x08e727a8 _ZN8CArcListD1Ev=0x08e72778 _ZTV4CArc=0x0986e90c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN8CCurNodeC1Ev=0x08e70ffc _ZN8CCurNodeC1EPK9CHBString=0x08e71034 _ZTV8CCurNode=0x0986d56c _ZN8CKeyNodeC2EPK9CHBString=0x08e73070 _ZdlPv=0x0807e414 _ZN8CKeyNodeD2Ev=0x08e72088 */
#include "CArc.h"

extern const char sourceFileArc[] __asm__("s_0986e8f8");
extern const unsigned short freeNodeMark __asm__("d_0986e7e2");
extern const unsigned short invalidNodeMark __asm__("d_0986e7e0");

CHBString CArc::getName() const
{
    if (!m_name)
        hbAssertFailed(56, sourceFileArc);
    if (m_name)
        return *m_name;
    return CHBString();
}

CArc::CArc(const CHBString *name, CFufObject *source)
    : m_name(name), m_range(), m_source(source), m_44(0), m_48(0)
{
}

CArc::~CArc()
{
    delete m_48;
    delete m_source;
    m_name = 0;
    m_44 = 0;
}

void CArc::completeTargets()
{
    if (m_targets.count() == 0)
        m_targets.append(defaultArcTarget);
}

CCurNode::CCurNode() : CKeyNode(0), m_mark(0), m_freeMark(0)
{
}

CCurNode::CCurNode(const CHBString *key)
    : CKeyNode(key), m_mark(CFufEnvironment::instance()->m_mark), m_freeMark(freeNodeMark)
{
}

int CCurNode::isFree()
{
    if (!CFufEnvironment::instance()->isMarkUsed(m_mark)
        || (m_freeMark != freeNodeMark && CFufEnvironment::instance()->isMarkUsed(m_freeMark)))
        return 0;
    m_freeMark = freeNodeMark;
    return 1;
}

void CCurNode::mark()
{
    m_freeMark = isFree() ? freeNodeMark : invalidNodeMark;
    m_mark = invalidNodeMark;
}

void CCurNode::refreshMark()
{
    if (m_freeMark == freeNodeMark || !CFufEnvironment::instance()->isMarkUsed(m_freeMark))
        m_freeMark = CFufEnvironment::instance()->m_mark;
}
