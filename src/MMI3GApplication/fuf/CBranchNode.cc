/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZN11CBranchNodeD0Ev=0x08e6281c _ZTV11CBranchNode=0x0986d970 _ZN16CConstituentNodeD2Ev=0x08e624e4 _ZN7CHBListIP15CPatternCommandED1Ev=0x08e6272c _ZN7CHBListIP15CPatternCommandEixEi=0x08e5dd64 _ZN15CFeatureTypeRefD1Ev=0x08e5a73c _ZN7CHBListIP16CConstituentNodeEixEi=0x08e61428 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CConstituentNode.h"

template <> CHBList<CPatternCommand *>::~CHBList();
template <> CPatternCommand *&CHBList<CPatternCommand *>::operator[](int i);
template <> CConstituentNode *&CHBList<CConstituentNode *>::operator[](int i);

extern const char sourceFileBranchNode[] __asm__("s_0986d9c4");
extern const char textLevelPrefix[] __asm__("s_0986d9d4");
extern const char textLevelSeparator[] __asm__("d_0986d9d8");
extern const char textLevelSuffix[] __asm__("d_0986d9dc");
extern const char textTypeSeparator[] __asm__("d_0986d9e0");

class CFeatureType {
public:
    virtual ~CFeatureType();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual int isTop();
};

class CFeatureTypeHolder {
public:
    CFeatureType *get() const { return m_type; }
    CFeatureType *operator->() const { return m_type; }

    CFeatureType *m_type;
};

CHBString &appendNumber(CHBString &text, int number) __asm__("FUN_08e6211c");
CHBString &appendType(CHBString &text, const CFeatureType *type) __asm__("FUN_08e625f0");

inline CHBString &operator<<(CHBString &text, const char *value) { return text.append(value); }
inline CHBString &operator<<(CHBString &text, int value) { return appendNumber(text, value); }
inline CHBString &operator<<(CHBString &text, const CFeatureTypeHolder &type) { return appendType(text, type.get()); }

void numberChildren(CConstituentNode *node) __asm__("FUN_08e62378");

class CTypedNode : public CConstituentNode {
public:
    CTypedNode();
    CHBString describeBranch() const __asm__("FUN_08e62684");

private:
    CHBList<CPatternCommand *> m_commands;
    CFeatureTypeHolder m_type;
};

void numberChildren(CConstituentNode *node)
{
    if (node->m_children.count()) {
        int i;
        for (i = 1; i < node->m_children.count(); i++) {
            node->m_children[i - 1]->m_32 = (int)node->m_children[i];
            node->m_children[i - 1]->m_position = i;
        }
        node->m_children[i - 1]->m_32 = 0;
        node->m_children[i - 1]->m_position = i;
    }
}

CHBString CTypedNode::describeBranch() const
{
    if (!m_type.get())
        hbAssertFailed(75, sourceFileBranchNode);
    CHBString text = getText();
    text << textLevelPrefix << m_position << textLevelSeparator << m_level.m_first << textLevelSuffix;
    if (!m_type->isTop())
        text << textTypeSeparator << m_type;
    return text;
}

CBranchNode::~CBranchNode()
{
    for (int i = 0; i < m_commands.count(); i++)
        delete m_commands[i];
}
