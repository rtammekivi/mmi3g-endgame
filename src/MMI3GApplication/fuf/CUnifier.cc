/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CConstituentNode.h"

struct SUnifierState {
    CConstituentNode *m_node;
    int m_alternative;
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
int isLeaf(CConstituentNode *node) __asm__("FUN_08e608f0");

class CUnifier {
public:
    int start(CConstituentNode *node) __asm__("FUN_08e60934");
    void backtrack() __asm__("FUN_08e60ac4");
    int advance() __asm__("FUN_08e60d08");
    int finish() __asm__("FUN_08e60b2c");
    int descend(CConstituentNode *node) __asm__("FUN_08e60c50");
    int resume() __asm__("FUN_08e61118");
    int resume(CConstituentNode *next) __asm__("FUN_08e60fa4");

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
    if (isLeaf(node))
        return start(node);
    return descend(node);
}
