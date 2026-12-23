/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN12CUnifiedTypeD1Ev=0x08e5a73c _ZN13CPatternValueD1Ev=0x08e60970 _ZN16SUnifierPositionC1EP16CConstituentNodeS1_=0x08e60884 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CConstituentNode.h"

extern const char sourceFileBranchTraversor[] __asm__("s_0986d800");

struct SUnifierState {
    CConstituentNode *m_node;
    CConstituentNode *m_alternative;
};

struct SUnifierPosition : SUnifierState {
    SUnifierPosition(CConstituentNode *node, CConstituentNode *alternative);
};

class CPatternValue : public CPatternRef {
public:
    CPatternValue(const CPatternValue &other);
    ~CPatternValue();
};

class CUnifiedType {
public:
    CUnifiedType(const CUnifiedType &other);
    ~CUnifiedType();
    CFeatureNode *get() const { return m_type; }
    CPatternValue getPattern() const __asm__("FUN_08e60a48");

private:
    CFeatureNode *m_type;
};

struct CFeatureValueList {
    CUnifiedType getValue() __asm__("FUN_08e6d474");

    int m_0;
};

struct CFeatureEntry {
    int m_0[27];
    CFeatureValueList m_values;
};

class CConstituentPatterns {
public:
    int contains(const CHBString *key) const { return seek(key) != 0; }
    CConstituentNode *&operator[](const CHBString *const &key) __asm__("FUN_08e60a10");

private:
    int seek(const CHBString *key) const __asm__("FUN_08c7bd40");
};

struct SNodeData {
    int m_0[6];
    int m_condition;
    int m_28[3];
    CConstituentPatterns *m_patterns;
};

struct SPathEntry {
    int m_0[2];
    SNodeData *m_data;
};

class CPathNode : public CConstituentNode {
public:
    CPathNode();

    int m_path0[2];
    SPathEntry m_path;
};

class CNodeMarks {
public:
    void allocate() __asm__("FUN_08e726b0");
    void release() __asm__("FUN_08e72650");
};

struct SMarkedEnvironment {
    static SMarkedEnvironment *instance() __asm__("FUN_08e72610");

    int m_0[7];
    CNodeMarks m_marks;
};

extern SUnifierState unificationState __asm__("d_09a5b238");
extern CConstituentNode *resumedNode __asm__("d_09a5b24c");

SUnifierState &getLast(CHBList<SUnifierState> &states) __asm__("FUN_08e60aac");
void removeLast(CHBList<SUnifierState> &states) __asm__("FUN_08e60994");

void clearFrozenNodes() __asm__("FUN_08e76bc0");
int visit(int level, CConstituentNode *node) __asm__("FUN_08e5e89c");
void append(CHBList<SUnifierState> &states, const SUnifierState &state) __asm__("FUN_08e60f88");
CPatBranchNode *getPatternBranch(CConstituentNode *node) __asm__("FUN_08e608f0");
CBranchNode *getBranch(CConstituentNode *node) __asm__("FUN_08e608a8");
int getBranchPosition(CBranchNode *node) __asm__("FUN_08e60896");
void push(CPatBranchNode *node, const CPatternRef &pattern) __asm__("FUN_08e61ac4");
CUnifiedType unifyBranch(int level, int position) __asm__("FUN_08e5e5bc");
int getPathPosition(CConstituentNode *node) __asm__("FUN_08e608cc");
int unify(int level, int position, const CUnifiedType &type) __asm__("FUN_08e5e608");
void leave(int level, CConstituentNode *node) __asm__("FUN_08e5e6e8");
CPathNode *getPathNode(CConstituentNode *node) __asm__("FUN_08e5e45c");
int enter(int level, CPathNode *node, int type) __asm__("FUN_08e5e93c");
CConstituentNode *evaluate(int type, const int *condition, int isNegated) __asm__("FUN_08e6e87c");
CFeatureEntry *getFeatureEntry(const CConstituentNode *node) __asm__("FUN_08e6dde4");
int getConstituentSet(CFeatureNode *type) __asm__("FUN_08e5efdc");
const CHBString *getSetName(int set) __asm__("FUN_08e740e8");

static inline int getAlternativeSet(const CConstituentNode *alternative)
{
    CFeatureNode *type = getFeatureEntry(alternative)->m_values.getValue().get();
    return getConstituentSet(type);
}

class CUnifier {
public:
    int start(CConstituentNode *node) __asm__("FUN_08e60934");
    void backtrack() __asm__("FUN_08e60ac4");
    int advance() __asm__("FUN_08e60d08");
    int finish() __asm__("FUN_08e60b2c");
    int descend(CConstituentNode *node) __asm__("FUN_08e60c50");
    int resume() __asm__("FUN_08e61118");
    int resume(CConstituentNode *next) __asm__("FUN_08e60fa4");
    int proceed() __asm__("FUN_08e61178");
    int expand(CBranchNode *node) __asm__("FUN_08e60b64");

private:
    int m_level;
    CConstituentNode *m_root;
    CHBList<SUnifierState> m_states;
    SUnifierState m_current;
};

int CUnifier::start(CConstituentNode *node)
{
    m_current.m_node = node;
    if (node)
        SMarkedEnvironment::instance()->m_marks.allocate();
    SUnifierState none = {0, 0};
    unificationState = none;
    return 0;
}

void CUnifier::backtrack()
{
    SUnifierState state = getLast(m_states);
    removeLast(m_states);
    m_current.m_node = state.m_node;
    m_current.m_alternative = state.m_alternative;
    if (state.m_node)
        SMarkedEnvironment::instance()->m_marks.release();
}

int CUnifier::resume()
{
    CConstituentNode *node = resumedNode;
    resumedNode = 0;
    while (node != m_root) {
        CConstituentNode *next = node->next();
        if (next)
            return resume(next);
        node = node->getNextSibling();
    }
    return 1;
}

int CUnifier::advance()
{
    if (!m_current.m_node) {
        clearFrozenNodes();
        return finish();
    }
    CConstituentNode *node = m_current.m_node->next();
    if (!node)
        return finish();
    visit(m_level, node->getFirst());
    if (getPatternBranch(node))
        return start(node);
    return descend(node);
}

int CUnifier::descend(CConstituentNode *node)
{
    if (m_current.m_alternative) {
        CUnifiedType type = getFeatureEntry(m_current.m_alternative)->m_values.getValue();
        while (node && !unify(m_level, getPathPosition(node), type)) {
            m_current.m_node = node;
            node = node->next();
        }
        if (!node) {
            leave(m_level, m_current.m_node->getFirst());
            return finish();
        }
    }
    return start(node);
}

int CUnifier::proceed()
{
    if (!m_current.m_node)
        hbAssertFailed(111, sourceFileBranchTraversor);
    CConstituentNode *next = (CConstituentNode *)m_current.m_node->getType();
    if (next)
        return resume(next);
    CConstituentNode *node = m_current.m_node->getFirst();
    while (node != m_root) {
        if (!node)
            hbAssertFailed(125, sourceFileBranchTraversor);
        next = node->next();
        if (next)
            return resume(next);
        node = node->getNextSibling();
    }
    return 1;
}

int CUnifier::expand(CBranchNode *node)
{
    if (!node)
        hbAssertFailed(266, sourceFileBranchTraversor);
    CUnifiedType type = unifyBranch(m_level, getBranchPosition(node));
    if (!type.get())
        return finish();
    if (!node)
        hbAssertFailed(273, sourceFileBranchTraversor);
    CPatternValue pattern = type.getPattern();
    CPatBranchNode *branch = getPatternBranch((CConstituentNode *)node->getType());
    if (!branch || !pattern.get())
        hbAssertFailed(276, sourceFileBranchTraversor);
    push(branch, pattern);
    return start(branch);
}

int CUnifier::resume(CConstituentNode *next)
{
    append(m_states, SUnifierPosition(m_current.m_node, m_current.m_alternative));
    int type = visit(m_level, next);
    if (getBranch(next))
        return expand(getBranch(next));
    CPathNode *node = getPathNode(next);
    if (enter(m_level, node, type)) {
        const int *condition = &node->m_path.m_data->m_condition;
        CConstituentNode *alternative = 0;
        if (*condition)
            alternative = evaluate(type, condition, 0);
        m_current.m_alternative = alternative;
        if (alternative) {
            CConstituentPatterns *patterns = node->m_path.m_data->m_patterns;
            if (patterns) {
                int set = getAlternativeSet(alternative);
                if (set) {
                    const CHBString *name = getSetName(set);
                    if (patterns->contains(name))
                        return start((*patterns)[name]);
                }
            }
        }
        return descend((CConstituentNode *)node->getType());
    }
    resumedNode = node;
    leave(m_level, node);
    start(0);
    return 3;
}
