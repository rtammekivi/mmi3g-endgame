/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZN10CFufObjectC2Ev=0x08084be0 _ZN10CFufObjectD2Ev=0x08084bf8 _ZTV16CConstituentNode=0x0986d908 _ZN16CConstituentNodeC2EPS_S0_iiP15CFufEnvironment=0x08e62300 _ZN16CConstituentNodeD0Ev=0x08e623fc _ZN17CConstituentLevelC1ERKiS1_=0x08121294 _ZN17CConstituentLevelD1Ev=0x081135f0 _ZN7CHBListIP16CConstituentNodeEC1Ev=0x08e62178 _ZN7CHBListIP16CConstituentNodeED1Ev=0x08e62270 _ZN7CHBListIP16CConstituentNodeEixEi=0x08e61428 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CConstituentNode.h"

template <> CHBList<CConstituentNode *>::CHBList();
template <> CHBList<CConstituentNode *>::~CHBList();
template <> CConstituentNode *&CHBList<CConstituentNode *>::operator[](int i);

extern const char textUnnumbered[] __asm__("s_0986d950");
extern const char textOpen[] __asm__("s_0986d95c");
extern const char textClose[] __asm__("s_0986d960");
extern const char textSeparator[] __asm__("s_0986d964");
extern const char textNull[] __asm__("s_0986d9ac");

CHBString describeType(int type) __asm__("FUN_08e7122c");
CHBString &appendType(CHBString &text, int type) __asm__("FUN_08e6211c");
CHBString &appendNode(CHBString &text, const CConstituentNode *node) __asm__("FUN_08e625f0");

CConstituentNode::CConstituentNode(CConstituentNode *root, CConstituentNode *parent, int index, int level,
                                   CFufEnvironment *environment)
    : m_root(root), m_parent(parent), m_index(index), m_level(level, level), m_position(1),
      m_number(environment->getNodeAmount()), m_32(0), m_environment(environment)
{
    environment->m_nodeAmount++;
}

CConstituentNode::~CConstituentNode()
{
    for (int i = 0; i < getChildAmount(); i++)
        delete m_children[i];
}

CConstituentNode *CConstituentNode::getFirst()
{
    if (m_children.count())
        return m_children[0];
    return 0;
}

CHBString CConstituentNode::toString() const
{
    return getText();
}

CHBString &appendType(CHBString &text, int type)
{
    return text.append(describeType(type));
}

CHBString &appendNode(CHBString &text, const CConstituentNode *node)
{
    return text.append(node ? node->describe() : CHBString(textNull));
}

CHBString CConstituentNode::describeLevel(bool isShort) const
{
    if (isUnnumbered())
        return CHBString(textUnnumbered);
    if (isShort)
        return getLevelText();
    CHBString text = getLevelText();
    appendType(text.append(textOpen), m_level.m_first);
    if (m_level.m_first == m_level.m_last)
        text.append(textClose);
    else
        appendType(text.append(textSeparator), m_level.m_last).append(textClose);
    return text;
}
