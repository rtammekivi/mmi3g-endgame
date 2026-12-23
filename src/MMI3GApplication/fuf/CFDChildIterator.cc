/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZN11CFeatureRefD1Ev=0x08e5a73c _ZN10CChildLinkC1ERKPKvP7CFDNode=0x08e6ede8 _ZN7CArcEndC1ERKPKvRKP7CFDNode=0x08e6de8e _ZN7CArcEndD1Ev=0x08e5b1fc */
#include "CPatternType.h"

extern const char sourceFileFDChildIterator[] __asm__("s_0986e4dc");

class CFDNode;

class CArcTable {
public:
    int next(int position) const __asm__("FUN_08c7c3a0");
    int isUsed(int position) const __asm__("FUN_08e6e0d0");
    const void *&getKey(int position) __asm__("FUN_08e6e0a0");
    CFDNode *&getNode(int position) __asm__("FUN_08e6e0b8");

private:
    int m_0[12];
};

class CUnionLink {
public:
    CFDNode *getNext() __asm__("FUN_08e6dca0");

private:
    int m_0[8];
};

class CFDNode {
public:
    int getFirstArc() __asm__("FUN_08e6eebc");

    int m_0[3];
    CUnionLink m_link;
    CArcTable m_arcs;
};

CFeatureEntry *getEntry(CFDNode *node) __asm__("FUN_08e6dde4");

class CArcEnd {
public:
    CArcEnd(const void *const &arc, CFDNode *const &node);
    ~CArcEnd();

private:
    const void *m_arc;
    CFDNode *m_node;
};

class CChildLink {
public:
    CChildLink(const void *const &arc, CFDNode *node);

private:
    int m_0[3];
};

class CChildLinks {
public:
    void append(CChildLink *link) __asm__("FUN_08e6ef48");
    int count() const { return m_count; }
    CArcEnd &getFirst() const { return *m_first; }

private:
    int m_count;
    CArcEnd *m_first;
    int m_8;
};

class CFDChildIterator {
public:
    void next() __asm__("FUN_08e6efa8");

private:
    CFDNode *m_start;
    CFDNode *m_node;
    CArcTable *m_arcs;
    int m_position;
    CChildLinks m_links;
    struct CChild {
        CChild &assign(const CArcEnd &child) __asm__("FUN_08e6ef18");

        int m_0[2];
    } m_child;
};

void CFDChildIterator::next()
{
    if (!m_node)
        hbAssertFailed(85, sourceFileFDChildIterator);
    for (;;) {
        while (!m_position) {
            m_node = m_node->m_link.getNext();
            if (m_node == m_start) {
                m_node = 0;
                if (m_links.count())
                    m_child.assign(m_links.getFirst());
                return;
            }
            m_position = m_node->getFirstArc();
            m_arcs = &m_node->m_arcs;
        }
        if (m_arcs->isUsed(m_position)) {
            int isLinked = getEntry(m_arcs->getNode(m_position))->m_values.getValue()->slot5();
            if (isLinked) {
                const void *arc = m_arcs->getKey(m_position);
                CChildLink *link = new CChildLink(arc, m_arcs->getNode(m_position));
                m_links.append(link);
            } else {
                const void *arc = m_arcs->getKey(m_position);
                CArcEnd child(arc, m_arcs->getNode(m_position));
                m_child.assign(child);
                return;
            }
        }
        m_position = m_arcs->next(m_position);
    }
}
