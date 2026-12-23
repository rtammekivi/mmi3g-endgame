/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN11CFeatureRefD1Ev=0x08e5a73c _ZN11CFeatureRefC1EP12CFeatureNode=0x08e5ac24 _ZN11CFeatureRefC1ERKS_=0x08e5e69c _ZN10CArcCursorC1EP16CConstituentNode=0x08e6552c _ZN16CFDGraphIteratorC1EP16CConstituentNode=0x08e6ece8 _ZN16CFDGraphIteratorD1Ev=0x08e6eaf4 */
#include "CPatternType.h"

extern const char sourceFileCombiner[] __asm__("s_0986e3d0");

class CNodeList {
public:
    int count() const { return m_count; }
    void resize(int count, CConstituentNode *const &fill) __asm__("FUN_08e6ca8c");
    void append(CConstituentNode *const &node) __asm__("FUN_08e68164");
    CConstituentNode *&getLast() __asm__("FUN_08e6c728");
    void removeLast() __asm__("FUN_08e6c3c8");

private:
    int m_count;
    int m_4[3];
};

extern CNodeList visitedNodes __asm__("d_09d11520");

struct SFufTypes {
    static SFufTypes *instance() __asm__("FUN_08e72610");
    const CFeatureRef &getBottomType() const __asm__("FUN_08e5b964");
};

struct SArcEnd {
    int m_0;
    CConstituentNode *m_node;
};

class CArcCursor {
public:
    CArcCursor(CConstituentNode *node);
    int isEnd() const __asm__("FUN_08e65540");
    const SArcEnd *get() const __asm__("FUN_08e6556c");
    void next() __asm__("FUN_08e6dcb8");

private:
    int m_0[2];
};

class CFDGraphIterator {
public:
    CFDGraphIterator(CConstituentNode *node);
    ~CFDGraphIterator();
    int isEnd() const __asm__("FUN_08e6eade");
    CConstituentNode *getNode() const __asm__("FUN_08e6c320");
    void next() __asm__("FUN_08e6ecc4");

private:
    int m_0[8];
};

typedef int (*NodeCheck)(CConstituentNode *node);

int isRestrictable(CConstituentNode *node) __asm__("FUN_08e6c3e4");
void setNodeType(CConstituentNode *node, const CFeatureRef &type) __asm__("FUN_08e6dec8");
int visitNodes(CConstituentNode *node, NodeCheck check) __asm__("FUN_08e6caf8");
CFeatureRef restrictNode(CConstituentNode *node, const CFeatureRef &value) __asm__("FUN_08e6cc1c");

int visitNodes(CConstituentNode *node, NodeCheck check)
{
    if (!check)
        hbAssertFailed(246, sourceFileCombiner);
    visitedNodes.resize(0, 0);
    for (CFDGraphIterator iterator(node); !iterator.isEnd(); iterator.next()) {
        visitedNodes.append(iterator.getNode());
        if (!check(iterator.getNode()))
            return 0;
    }
    return 1;
}

CFeatureRef restrictNode(CConstituentNode *node, const CFeatureRef &value)
{
    if (!value->slot4())
        hbAssertFailed(160, sourceFileCombiner);
    if (!visitNodes(node, isRestrictable))
        return CFeatureRef(0);
    for (int i = visitedNodes.count(); i; i--) {
        const CFeatureRef &type = SFufTypes::instance()->getBottomType();
        setNodeType(visitedNodes.getLast(), type);
        visitedNodes.removeLast();
    }
    if (!value->slot12()) {
        for (CArcCursor cursor(node); !cursor.isEnd(); cursor.next()) {
            CFeatureRef child = getFeatureEntry(cursor.get()->m_node)->m_values.getValue();
            if (child->slot12())
                return CFeatureRef(0);
            if (!child->slot6())
                hbAssertFailed(186, sourceFileCombiner);
        }
    }
    return value;
}
