/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN17CConstituentLevelD1Ev=0x081135f0 _ZN15CFeatureTypeRefD1Ev=0x08e5a73c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CConstituentNode.h"

extern const char sourceFileBareGrammar[] __asm__("s_0986da50");

typedef CHBList<CConstituentNode *> CNodeStack;

CHBString describeFeature(CFeatureNode *feature) __asm__("FUN_08e7122c");
CConstituentNode *&getLast(CNodeStack &stack) __asm__("FUN_08e63270");
void removeLast(CNodeStack &stack) __asm__("FUN_08e62f3a");
void numberChildren(CConstituentNode *node) __asm__("FUN_08e62378");
CConstituentLevel getLevel(CConstituentNode *node) __asm__("FUN_08e61ee8");
CConstituentNode *popNode(CNodeStack &stack) __asm__("FUN_08e63360");
void setNodeType(CConstituentNode *node, const CFeatureTypeRef &type) __asm__("FUN_08e63030");

class CConstituentTypes {
public:
    CFeatureTypeRef getType(CConstituentNode *node) __asm__("FUN_08e6361c");
};

class CBareGrammar {
public:
    int closeConstituent() __asm__("FUN_08e6370c");

private:
    int m_0[10];
    CNodeStack m_openNodes;
    int m_56;
    CConstituentNode *m_node;
    CConstituentTypes m_types;
};

class CFeatureHolder {
public:
    CHBString describe() const __asm__("FUN_08e61300");

private:
    int m_0[4];
    CFeatureNode *m_feature;
};

CHBString CFeatureHolder::describe() const
{
    return describeFeature(m_feature);
}

CConstituentNode *popNode(CNodeStack &stack)
{
    CConstituentNode *node = getLast(stack);
    numberChildren(node);
    removeLast(stack);
    CConstituentNode *parent = getLast(stack);
    parent->setLevel(getLevel(node).m_last);
    return parent;
}

int CBareGrammar::closeConstituent()
{
    if (!m_node)
        hbAssertFailed(279, sourceFileBareGrammar);
    popNode(m_openNodes);
    CConstituentNode *node = m_node;
    setNodeType(node, m_types.getType(node));
    return 1;
}
