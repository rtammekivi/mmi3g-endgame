#ifndef CTMCSCOUTTREE_H
#define CTMCSCOUTTREE_H

#pragma interface

#include "tmcJobs.h"

struct TmcTreeNode {
    unsigned short m_left;
    unsigned short m_right;
    unsigned m_key;
    int m_data;
    unsigned short m_order;
    unsigned m_message : 24 __attribute__((packed));
    unsigned m_distance : 9;
    unsigned m_next : 15;
};

class CTmcScoutTree {
public:
    virtual void changed();
    virtual void trace(const TmcTreeNode *node, const char *text);
    TmcTreeNode *root(unsigned index) __asm__("FUN_08257c68");
    void freeIndex(unsigned index) __asm__("FUN_08257ca0");
    void freeNode(TmcTreeNode *node) __asm__("FUN_08257d04");
    void addSubtree(TmcTreeNode *node, unsigned index) __asm__("FUN_08257d2c");
    TmcTreeNode *allocateNode() __asm__("FUN_08257da0");
    int compareNode(const TmcTreeNode *node, int atEnd, int distance, int order) __asm__("FUN_08257e40");
    TmcTreeNode *findNode(unsigned key, unsigned short **link) __asm__("FUN_08257e94");
    int add(unsigned key, unsigned message, int distance, int order, int atEnd, int data, int unique) __asm__("FUN_08257f48");
    int remove(unsigned key, unsigned message, int distance, int order, int atEnd, int data, int exact) __asm__("FUN_08258250");
    void clear() __asm__("FUN_08258454");
    void resize(unsigned capacity) __asm__("FUN_082584c8");
    int isUsed() const { return m_free != m_available; }
    TmcTreeNode *nodeAt(unsigned index) const { return &m_nodes[index]; }

private:
    int indexOf(const TmcTreeNode *node) const { return node - m_nodes; }

    TmcTreeNode *m_nodes;
    unsigned m_capacity;
    unsigned m_available;
    unsigned m_free;
    unsigned m_minimumFree;
    unsigned short m_roots[128];
    unsigned char *m_marks;
    unsigned m_marksSize;
};

#endif
