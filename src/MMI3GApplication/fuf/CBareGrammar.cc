/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZN11CBranchNodeC1EP15CFufEnvironment=0x08e62754 _ZN15CFeatureTypeRefC1ERKS_=0x08e5e69c _ZN17CConstituentLevelD1Ev=0x081135f0 _ZN15CFeatureTypeRefD1Ev=0x08e5a73c */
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

void *operator new(unsigned size) throw();
void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
extern const char textInterruptFail[] __asm__("s_0986da5c");

class CFeatureNode {
public:
    virtual ~CFeatureNode();
    virtual CHBString describe() const;
    virtual void slot3();
    virtual int isConstituentSet() const;
};

class CConstituentPatterns {
public:
    int contains(const CHBString *key) const { return seek(key) != 0; }
    int add(const CHBString *const &key, CConstituentNode *const &node) __asm__("FUN_08e635d4");

private:
    int seek(const CHBString *key) const __asm__("FUN_08c7bd40");
};

struct SNodeData {
    int m_0[10];
    CConstituentPatterns *m_patterns;
};

struct SPathEntry {
    int m_0[2];
    SNodeData *m_data;
};

class CNodeEntry : public CConstituentNode {
public:
    CNodeEntry();

    int m_path0[2];
    SPathEntry m_path;
};

struct SOpenBranch {
    int m_0[3];
    CFeatureTypeRef m_type;
};

void append(CNodeStack &stack, CConstituentNode *const &node) __asm__("FUN_08e62ac4");
CNodeEntry *getNodeEntry(CConstituentNode *node) __asm__("FUN_08e5e45c");
const CFeatureTypeRef &getTopType(const CFufEnvironment *environment) __asm__("FUN_08e5b976");
int getConstituentSet(CFeatureNode *type) __asm__("FUN_08e5efdc");
const CHBString *getSetName(int set) __asm__("FUN_08e740e8");

class CConstituentTypes {
public:
    void open(CConstituentNode *node) __asm__("FUN_08e63cc8");
    SOpenBranch &getLast() __asm__("FUN_08e6343c");
    void removeLast() __asm__("FUN_08e62f20");
    CFeatureTypeRef getType(CConstituentNode *node) __asm__("FUN_08e6361c");
};

struct SGrammarState {
    static SGrammarState *instance() __asm__("FUN_08e72610");

    int m_0[15];
    int m_isInterrupted;
};

class CBareGrammar {
public:
    int openConstituent() __asm__("FUN_08e63df8");
    int closeConstituent() __asm__("FUN_08e6370c");

private:
    int m_0[10];
    CNodeStack m_openNodes;
    int m_56;
    CBranchNode *m_node;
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

int CBareGrammar::openConstituent()
{
    if (SGrammarState::instance()->m_isInterrupted)
        hbFatal(264, sourceFileBareGrammar, textInterruptFail);
    CConstituentNode *parent = getNodeEntry(getLast(m_openNodes));
    if (!parent)
        hbAssertFailed(267, sourceFileBareGrammar);
    m_node = new CBranchNode((CFufEnvironment *)this);
    parent->adopt(m_node);
    append(m_openNodes, m_node);
    m_types.open(m_node);
    return 1;
}

CFeatureTypeRef CConstituentTypes::getType(CConstituentNode *node)
{
    if (!node)
        hbAssertFailed(66, sourceFileBareGrammar);
    CFeatureTypeRef type = getLast().m_type;
    removeLast();
    if (type->isConstituentSet()) {
        CConstituentPatterns *patterns = getNodeEntry(node->getFirst())->m_path.m_data->m_patterns;
        if (patterns) {
            int set = getConstituentSet(type.get());
            if (set) {
                const CHBString *name = getSetName(set);
                if (!patterns->contains(name))
                    patterns->add(name, node);
            }
        }
    } else {
        type = getTopType(CFufEnvironment::instance());
    }
    return type;
}
