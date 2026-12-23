/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN17CConstituentLevelD1Ev=0x081135f0 _ZN15CFeatureTypeRefD1Ev=0x08e5a73c _ZN11SOpenBranchC1EP9CNodeListiiRK15CFeatureTypeRef=0x08e62c50 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CConstituentNode.h"

extern const char sourceFileBareGrammar[] __asm__("s_0986da50");

typedef CHBList<CConstituentNode *> CNodeStack;

class CNodeList {
public:
    int count() const { return m_count; }
    CConstituentNode *&operator[](int index) __asm__("FUN_08e5e77c");

private:
    int m_count;
};

struct SOpenBranch {
    SOpenBranch(CNodeList *nodes, int position, int skipped, const CFeatureTypeRef &type);

    CNodeList *m_nodes;
    int m_position;
    int m_skipped;
    CFeatureTypeRef m_type;
};

class CBranchStack {
public:
    SOpenBranch &getLast() __asm__("FUN_08e6343c");
    void accept(CConstituentNode *node) __asm__("FUN_08e63564");
    void open(CConstituentNode *node) __asm__("FUN_08e63cc8");
    void append(const SOpenBranch &branch) __asm__("FUN_08e63cac");

private:
    int m_0[7];
    CNodeList *m_nodes;
};

struct SPathData {
    int m_0[6];
    CNodeList m_nodes;
};

struct SPathEntry {
    int m_0[2];
    SPathData *m_data;
};

struct SNodeEntry {
    int m_0[16];
    SPathEntry m_path;
};

SNodeEntry *getNodeEntry(CConstituentNode *node) __asm__("FUN_08e5e45c");
const CFeatureTypeRef &getTopType(const CFufEnvironment *environment) __asm__("FUN_08e5b976");
CConstituentNode *getLastNode(CNodeStack &stack) __asm__("FUN_08e63288");
CConstituentLevel getLevel(CConstituentNode *node) __asm__("FUN_08e61ee8");

class CBareGrammar {
public:
    void closeRoot() __asm__("FUN_08e632c0");

private:
    int m_0[10];
    CNodeStack m_openNodes;
    CConstituentNode *m_root;
    CConstituentNode *m_node;
};

void CBareGrammar::closeRoot()
{
    if (!m_root)
        hbAssertFailed(197, sourceFileBareGrammar);
    if (!m_node)
        hbAssertFailed(198, sourceFileBareGrammar);
    if (m_openNodes.count() != 1)
        hbAssertFailed(199, sourceFileBareGrammar);
    if (getLastNode(m_openNodes) != m_root)
        hbAssertFailed(200, sourceFileBareGrammar);
    {
        CConstituentLevel level = getLevel(m_node);
        m_root->setLevel(level.m_last);
    }
    m_node = 0;
}

void CBranchStack::accept(CConstituentNode *node)
{
    CNodeList *nodes = getLast().m_nodes;
    if (getLast().m_skipped == 0 && getLast().m_position < nodes->count() && node == (*nodes)[getLast().m_position])
        getLast().m_position++;
    else
        getLast().m_skipped++;
}

void CBranchStack::open(CConstituentNode *node)
{
    if (!node)
        hbAssertFailed(57, sourceFileBareGrammar);
    CNodeList *nodes = &getNodeEntry(node->getFirst())->m_path.m_data->m_nodes;
    m_nodes = nodes;
    append(SOpenBranch(nodes, 0, 0, getTopType(CFufEnvironment::instance())));
}
