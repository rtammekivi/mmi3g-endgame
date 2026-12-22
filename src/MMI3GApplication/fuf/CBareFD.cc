/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN11CFeatureRefD1Ev=0x08e5a73c _ZN11CFeatureRefC1EP12CFeatureNode=0x08e5ac24 _Znwj=0x0807e738 _ZN7CFDNodeC1EP7CBareFDRK11CFeatureRefPKvPS_=0x08e6e32c _ZN10CArcCursorC1EP16CConstituentNode=0x08e6552c */
#include "CPatternType.h"

extern const char sourceFileExtFD[] __asm__("s_0986e0d4");
extern const char sourceFileBareFD[] __asm__("s_0986e538");
extern const char textInterruptFail[] __asm__("s_0986e544");

struct SNodePath {
    int m_count;
};

CConstituentNode *getNode(const CConstituentNode *node, const CHBString *name, int create) __asm__("FUN_08e5b1a8");
const CHBString *&getName(SNodePath &path, int index) __asm__("FUN_08e5e77c");
CConstituentNode *findNode(CConstituentNode *node, SNodePath &path, int create) __asm__("FUN_08e6e87c");
CConstituentNode *getPatternOwner(CFeatureNode *node) __asm__("FUN_08e69f2c");

inline CFeatureNode *getNodeValue(const CConstituentNode *node)
{
    return getFeatureEntry(node)->m_values.getValue().m_node;
}

struct SFeatureRoot {
    int m_0;
    CConstituentNode *m_node;
};

class CNodeStorage {
public:
    CConstituentNode *createRoot() __asm__("FUN_08e5e880");
    void attach(CConstituentNode *root, const CHBString *name) __asm__("FUN_08e70524");
    int isEmpty() const __asm__("FUN_08e6f2bc");

    int m_0[8];
    CConstituentNode *m_first;
    int m_isUsed;
    int m_40[5];
};

struct SFufState {
    static SFufState *instance() __asm__("FUN_08e72610");

    const CFeatureRef &getBasicType(int index) const __asm__("FUN_08e6f200");
    const CFeatureRef &getNamedType(const CHBString *name) const __asm__("FUN_08e6f218");
    void setMark(int mark) __asm__("FUN_08e72704");

    int m_0[7];
    struct CNodeMarks {
        void reset(int mark) __asm__("FUN_08e72258");

        int m_0[8];
    } m_marks;
    int m_isInterrupted;
};

extern unsigned long long pendingFeatures __asm__("d_09a5b238");
extern const CHBString *rootNodeName __asm__("d_09d115a0");

struct SArcTarget {
    int m_0[3];
    const CHBString *m_name;
};

class CArcCursor {
public:
    CArcCursor(CConstituentNode *node);
    int isEnd() const __asm__("FUN_08e65540");
    const void *get() const __asm__("FUN_08e6556c");
    void next() __asm__("FUN_08e6dcb8");

private:
    int m_0[2];
};

struct SNodeStep {
    int m_0;
    CConstituentNode *m_node;
};

class CNodeSteps {
public:
    int count() const { return m_count; }
    SNodeStep &getLast() __asm__("FUN_08e6fa50");
    void removeLast() __asm__("FUN_08e6f3c4");

private:
    int m_count;
};

SArcTarget *getArcTarget(const void *arc) __asm__("FUN_08e70fec");
unsigned long long getFeatureMask(const CHBString *name) __asm__("FUN_08e72ccc");
CConstituentNode *createNode(CConstituentNode *node, const CHBString *name, const CFeatureRef &value) __asm__("FUN_08e69ed4");
void assignValue(CFeatureValueList *values, const CFeatureRef &value) __asm__("FUN_08e6da08");
int isCombined(const CFeatureRef &first, const CFeatureRef &second) __asm__("FUN_08e6c468");
int isRestricted(const CFeatureRef &first, const CFeatureRef &second) __asm__("FUN_08e6c348");
CFeatureRef combineNode(CConstituentNode *node) __asm__("FUN_08e6cbac");
CFeatureRef restrictNode(CConstituentNode *node, const CFeatureRef &value) __asm__("FUN_08e6cc1c");
int resolveNode(CConstituentNode *node) __asm__("FUN_08e6dfec");
CConstituentNode *findUnresolved(CNodeSteps *steps) __asm__("FUN_08e6fa68");

void hbFail(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

class CBareFD {
public:
    void initialize() __asm__("FUN_08e6fd10");
    CConstituentNode *find(const CHBString *name, const CFeatureRef &type) __asm__("FUN_08e6ff5c");
    int copyTo(const CHBString *name) __asm__("FUN_08e708d8");
    CConstituentNode *findPattern(CConstituentNode *node) __asm__("FUN_08e69f50");
    int search(int isFirst, const CFeatureRef &type, int *isFailed) __asm__("FUN_08e6fd8c");
    CConstituentNode *create(const CHBString *name, const CFeatureRef &type) __asm__("FUN_08e6fc3c");
    int unifyValue(const CFeatureRef &first, const CFeatureRef &second, CConstituentNode *node) __asm__("FUN_08e6fb38");
    CConstituentNode *unifyRoot(const CFeatureRef &type) __asm__("FUN_08e6fe3c");
    int assignType(const CHBString *name, const CHBString *type) __asm__("FUN_08e7079c");
    void open() __asm__("FUN_08e709a0");

private:
    int m_0;
    CNodeStorage m_storage;
    SFeatureRoot m_root;
    CFeatureRef m_value;
};

class CFDNode {
public:
    CFDNode(CBareFD *owner, const CFeatureRef &value, const void *arc, CFDNode *parent);

private:
    int m_0[35];
};

CConstituentNode *findNode(CConstituentNode *node, SNodePath &path, int create)
{
    for (int i = 0; i < path.m_count; i++) {
        CConstituentNode *next = getNode(node, getName(path, i), create);
        if (!next) {
            CFeatureRef value = getFeatureEntry(node)->m_values.getValue();
            return value->slot12() ? node : 0;
        }
        node = next;
    }
    return node;
}

CConstituentNode *CBareFD::findPattern(CConstituentNode *node)
{
    if (!node) {
        node = m_root.m_node;
        if (!node)
            hbAssertFailed(54, sourceFileExtFD);
    }
    CConstituentNode *path = getNode(node, pathSetName, 0);
    if (path) {
        CFeatureNode *value = getNodeValue(path);
        CConstituentNode *owner = getPatternOwner(value);
        if (owner)
            return owner;
        if (!value->slot11())
            hbAssertFailed(66, sourceFileExtFD);
    }
    return 0;
}

void CBareFD::initialize()
{
    m_root.m_node = m_storage.createRoot();
    m_value = getFeatureEntry(m_root.m_node)->m_values.getValue().m_node;
    if (!m_value.get())
        hbAssertFailed(302, sourceFileBareFD);
}

CConstituentNode *CBareFD::find(const CHBString *name, const CFeatureRef &type)
{
    CConstituentNode *node = 0;
    int isFailed = 0;
    int isRoot = search(1, type, &isFailed);
    if (!isFailed) {
        if (isRoot)
            return m_root.m_node;
        if (!m_value->slot6())
            hbAssertFailed(473, sourceFileBareFD);
        node = create(name, type);
    }
    return node;
}

int CBareFD::copyTo(const CHBString *name)
{
    if (SFufState::instance()->m_isInterrupted)
        hbFail(312, sourceFileBareFD, textInterruptFail);
    initialize();
    if (!m_value->slot12() && m_value->slot6())
        return 0;
    m_storage.attach(m_root.m_node, name);
    return 1;
}

CConstituentNode *findUnresolved(CNodeSteps *steps)
{
    while (steps->count()) {
        CConstituentNode *node = steps->getLast().m_node;
        if (resolveNode(node)) {
            if (pendingFeatures)
                hbAssertFailed(212, sourceFileBareFD);
            for (CArcCursor cursor(node); !cursor.isEnd(); cursor.next())
                pendingFeatures |= getFeatureMask(getArcTarget(cursor.get())->m_name);
            return node;
        }
        steps->removeLast();
    }
    return 0;
}

int CBareFD::unifyValue(const CFeatureRef &first, const CFeatureRef &second, CConstituentNode *node)
{
    if (!node)
        hbAssertFailed(380, sourceFileBareFD);
    CFeatureRef unified = first->unifyAt(second, getFeatureEntry(node), 0);
    if (!unified.m_node) {
        if (isCombined(first, second))
            unified = combineNode(node).m_node;
        else if (isRestricted(first, second))
            unified = restrictNode(node, second).m_node;
        if (!unified.m_node)
            return 0;
    }
    assignValue(&getFeatureEntry(node)->m_values, unified);
    return 1;
}

CConstituentNode *CBareFD::create(const CHBString *name, const CFeatureRef &type)
{
    if (!m_root.m_node)
        hbAssertFailed(438, sourceFileBareFD);
    CConstituentNode *node = getNode(m_root.m_node, name, 0);
    if (node) {
        CFeatureRef value = getFeatureEntry(node)->m_values.getValue();
        if (!value.m_node)
            hbAssertFailed(443, sourceFileBareFD);
        if (!unifyValue(value, type, node))
            return 0;
        return node;
    }
    if (type->slot14())
        return 0;
    return createNode(m_root.m_node, name, type);
}

int CBareFD::search(int isFirst, const CFeatureRef &type, int *isFailed)
{
    if (SFufState::instance()->m_isInterrupted) {
        hbFail(410, sourceFileBareFD, textInterruptFail);
        return 0;
    }
    initialize();
    if (m_value->slot12()) {
        if (type->slot11() || type->slot12())
            return 1;
        *isFailed = 1;
        return 0;
    }
    if (m_value->slot4()) {
        if (isFirst) {
            *isFailed = 1;
            return 0;
        }
    }
    return 0;
}

CConstituentNode *CBareFD::unifyRoot(const CFeatureRef &type)
{
    int isFailed = 0;
    int isRoot = search(0, type, &isFailed);
    CConstituentNode *root = m_root.m_node;
    if (!isFailed) {
        if (isRoot)
            return root;
        if (!m_value->slot4() && !m_value->slot6())
            hbAssertFailed(503, sourceFileBareFD);
        isFailed = unifyValue(m_value, type, m_root.m_node) ^ 1;
        if (!isFailed)
            return root;
    }
    if (pendingFeatures)
        hbAssertFailed(508, sourceFileBareFD);
    for (CArcCursor cursor(m_root.m_node); !cursor.isEnd(); cursor.next())
        pendingFeatures |= getFeatureMask(getArcTarget(cursor.get())->m_name);
    return 0;
}

int CBareFD::assignType(const CHBString *name, const CHBString *type)
{
    if (!m_root.m_node)
        hbAssertFailed(332, sourceFileBareFD);
    CConstituentNode *node = getNode(m_root.m_node, name, 0);
    if (node) {
        CFeatureRef value = getFeatureEntry(node)->m_values.getValue();
        if (!value.m_node)
            hbAssertFailed(337, sourceFileBareFD);
        if (!value->slot4()) {
            CFeatureRef unified = value->unifyAt(SFufState::instance()->getNamedType(type), getFeatureEntry(node), 0);
            if (!unified.m_node)
                return 0;
            assignValue(&getFeatureEntry(node)->m_values, unified);
        }
    } else {
        node = createNode(m_root.m_node, name, SFufState::instance()->getNamedType(type));
    }
    m_storage.attach(node, name);
    return 1;
}

void CBareFD::open()
{
    if (!m_storage.isEmpty() || m_storage.m_isUsed)
        hbAssertFailed(268, sourceFileBareFD);
    SFufState::instance()->setMark(0);
    SFufState::instance()->m_marks.reset(0);
    const CFeatureRef &type = SFufState::instance()->getBasicType(0);
    m_storage.m_first = (CConstituentNode *)new CFDNode(this, type, 0, 0);
    m_storage.attach(m_storage.m_first, rootNodeName);
}
