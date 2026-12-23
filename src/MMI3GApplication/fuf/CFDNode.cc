/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN11CFeatureRefD1Ev=0x08e5a73c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CFDNodeC1EP12SNodeStorageRK11CFeatureRefP8CCurNodePS_=0x08e6e32c _ZN7CFDNodeD1Ev=0x08e6e4c0 _ZN9SNodeMarkC2Ev=0x08e6dd28 _ZN10CUnionLinkC1EP7CFDNode=0x08e78748 _ZN10CUnionLinkD1Ev=0x08e6e1c4 _ZN9CArcTableC1ERKP7CFDNode=0x08e6e1ec _ZN9CArcTableD1Ev=0x08e6e2fc _ZN7CArcEndC1ERK11CCurNodeRefRKP7CFDNode=0x08e6de8e _ZN7CArcEndD1Ev=0x08e5b1fc _ZN11CNodeValuesC1EP7CFDNodeRK11CFeatureRef=0x08e6db0c _ZN11CNodeValuesD1Ev=0x08e6d3cc _ZN11CCurNodeRefC1Ev=0x08e711e2 _ZN11CCurNodeRefC1EP8CCurNode=0x08e711f4 _ZN8CCurNodeC1EPK9CHBString=0x08e71034 _ZN11CNodeCursorC1EP7CFDNode=0x08e6de18 */
#include "CArc.h"

void *operator new(unsigned size) throw();

class CHBTraceInfo;
extern const CHBTraceInfo nodeUnionTrace __asm__("d_09d11548");
extern const char sourceFileFDNode[] __asm__("s_0986e484");
extern const unsigned short invalidNodeMark __asm__("d_0986e7e0");

class CHBTrace {
public:
    CHBTrace(const CHBTraceInfo *info);
    ~CHBTrace();

private:
    int m_0;
};

class CFDNode;

struct SNodeStorage {
    int m_0[10];
    int m_nodeAmount;
};

struct SNodeMark {
    SNodeMark();

    unsigned short m_mark;
    int m_isUsed;
};

class CUnionLink {
public:
    CUnionLink(CFDNode *node);
    ~CUnionLink();
    CFDNode *getNext() __asm__("FUN_08e6dca0");
    void setNext(CFDNode *node) __asm__("FUN_08e78640");
    CFDNode *getRoot() __asm__("FUN_08e6dcf8");
    void setRoot(CFDNode *node) __asm__("FUN_08e785a4");
    void clear() __asm__("FUN_08e786dc");

private:
    int m_0[8];
};

class CCurNodeRef {
public:
    CCurNodeRef();
    CCurNodeRef(CCurNode *node);
    CCurNodeRef &operator=(const CCurNodeRef &other) __asm__("FUN_08e71204");
    CCurNode *get() const __asm__("FUN_08e7121c");

private:
    CCurNode *m_node;
};

class CArcTable {
public:
    CArcTable(CFDNode *const &fallback);
    ~CArcTable();
    int count() const __asm__("FUN_08c7c44a");
    int first() const __asm__("FUN_08c7c3fc");
    int next(int position) const __asm__("FUN_08c7c3a0");
    int seek(const CCurNodeRef &key) const __asm__("FUN_08e6e440");
    int contains(const CCurNodeRef &key) const __asm__("FUN_08e6e468");
    int isUsed(int position) const __asm__("FUN_08e6e0d0");
    CCurNodeRef &getKey(int position) __asm__("FUN_08e6e0a0");
    CFDNode *&getNode(int position) __asm__("FUN_08e6e0b8");
    CFDNode *&operator[](const CCurNodeRef &key) __asm__("FUN_08e6e5ec");
    int remove(const CCurNodeRef &key) __asm__("FUN_08e6e498");

private:
    int m_0[12];
};

class CArcEnd {
public:
    CArcEnd(const CCurNodeRef &arc, CFDNode *const &parent);
    ~CArcEnd();

private:
    CCurNodeRef m_arc;
    CFDNode *m_parent;
};

class CNodeValues {
public:
    CNodeValues(CFDNode *node, const CFeatureRef &value);
    ~CNodeValues();
    CFeatureRef getValue() __asm__("FUN_08e6d474");
    void assign(const CFeatureRef &value) __asm__("FUN_08e6da08");
    CFeatureRef freeze() __asm__("FUN_08e6da88");
    void reset() __asm__("FUN_08e6d738");
    unsigned getRank() const { return m_rank; }

private:
    int m_0[6];
    unsigned m_rank;
    int m_28;
};

class CFDNode : public SNodeMark {
public:
    CFDNode(SNodeStorage *storage, const CFeatureRef &value, CCurNode *arc, CFDNode *parent);
    ~CFDNode();
    CFDNode *getEntry() __asm__("FUN_08e6dde4");
    CFDNode *unite(CFDNode *other) __asm__("FUN_08e6def0");
    int resolve() __asm__("FUN_08e6dfec");
    void reset() __asm__("FUN_08e6e21c");
    CFDNode *addChild(CCurNode *arc, const CFeatureRef &value) __asm__("FUN_08e6e658");
    CFDNode *findChild(CCurNode *arc, int isAny) __asm__("FUN_08e6e770");
    CFeatureRef combine() __asm__("FUN_08e6cbac");
    CFDNode *takeMark(CFDNode *other) __asm__("FUN_08e6dda0");
    int getNumber() const { return m_storage ? m_storage->m_nodeAmount : 0; }

private:
    SNodeStorage *m_storage;
    CUnionLink m_link;
    CArcTable m_arcs;
    int m_number;
    int m_order;
    CArcEnd m_end;
    CNodeValues m_values;
};

class CNodeCursor {
public:
    CNodeCursor(CFDNode *node);
    int isEnd() const __asm__("FUN_08e6de2a");
    CFDNode *get() const __asm__("FUN_08e6de3e");
    void next() __asm__("FUN_08e6de50");

private:
    int m_0[2];
};

class CFeaturePattern {
public:
    virtual ~CFeaturePattern();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void reset();
};

CFeaturePattern *getResettable(CFeatureNode *type) __asm__("FUN_08e6dea4");

CFDNode *CFDNode::unite(CFDNode *other)
{
    if (!other)
        hbAssertFailed(291, sourceFileFDNode);
    CHBTrace trace(&nodeUnionTrace);
    CFDNode *next = m_link.getNext();
    CFDNode *otherNext = other->m_link.getNext();
    CFDNode *entry = getEntry();
    CFDNode *otherEntry = other->getEntry();
    m_link.setNext(otherNext);
    other->m_link.setNext(next);
    if ((entry->m_values.getRank() == otherEntry->m_values.getRank() && entry->m_order < otherEntry->m_order)
        || entry->m_values.getRank() > otherEntry->m_values.getRank()) {
        otherEntry->m_link.setRoot(entry);
        entry->takeMark(otherEntry);
        return entry;
    }
    entry->m_link.setRoot(otherEntry);
    otherEntry->takeMark(entry);
    return otherEntry;
}

int CFDNode::resolve()
{
    CFeatureRef value = getEntry()->m_values.getValue();
    if (!value.m_node || !value->slot13())
        return 0;
    if (!value->slot6())
        return 1;
    CFeatureRef combined = combine();
    if (combined.m_node) {
        getEntry()->m_values.assign(combined);
        return 0;
    }
    return 1;
}

void CFDNode::reset()
{
    m_link.clear();
    m_mark = invalidNodeMark;
    m_isUsed = 1;
    if (m_link.getRoot() == this) {
        CFeatureRef value = m_values.freeze();
        CFeaturePattern *pattern = getResettable(value.m_node);
        if (pattern)
            pattern->reset();
    } else {
        m_values.reset();
    }
    for (int position = m_arcs.first(); position; position = m_arcs.next(position)) {
        m_arcs.getKey(position).get()->mark();
        m_arcs.getNode(position)->reset();
    }
}

CFDNode::CFDNode(SNodeStorage *storage, const CFeatureRef &value, CCurNode *arc, CFDNode *parent)
    : m_storage(storage), m_link(this), m_arcs(0), m_number(getNumber()), m_order(m_number), m_end(arc, parent),
      m_values(this, value)
{
    if (!m_storage)
        hbAssertFailed(55, sourceFileFDNode);
    if (m_storage)
        m_storage->m_nodeAmount++;
}

CFDNode::~CFDNode()
{
    if (!m_storage)
        hbAssertFailed(66, sourceFileFDNode);
    if (m_storage)
        m_storage->m_nodeAmount--;
    while (m_arcs.count()) {
        CCurNodeRef key;
        int position = m_arcs.first();
        key = m_arcs.getKey(position);
        CFDNode *node = m_arcs.getNode(position);
        m_arcs.remove(key);
        delete key.get();
        m_arcs.next(position);
        delete node;
    }
}

CFDNode *CFDNode::addChild(CCurNode *arc, const CFeatureRef &value)
{
    if (!arc)
        hbAssertFailed(264, sourceFileFDNode);
    int position = m_arcs.seek(arc);
    if (!position) {
        CCurNode *copy = new CCurNode(arc->getKey());
        return m_arcs[copy] = new CFDNode(m_storage, value, copy, this);
    }
    m_arcs.getNode(position)->getEntry()->m_values.assign(value);
    m_arcs.getKey(position).get()->clearMark();
    return m_arcs.getNode(position);
}

CFDNode *CFDNode::findChild(CCurNode *arc, int isAny)
{
    if (!isAny) {
        int isClosed = getEntry()->m_values.getValue()->slot6() ^ 1;
        if (isClosed)
            return 0;
    }
    for (CNodeCursor cursor(this); !cursor.isEnd(); cursor.next()) {
        CCurNodeRef key(arc);
        if (cursor.get()->m_arcs.contains(key)) {
            int position = cursor.get()->m_arcs.seek(key);
            if (cursor.get()->m_arcs.isUsed(position))
                return cursor.get()->m_arcs[key];
        }
    }
    return 0;
}
