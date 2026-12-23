/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN11CFeatureRefD1Ev=0x08e5a73c _ZN11CFeatureRefC1EP12CFeatureNode=0x08e5ac24 _ZN11CFeatureRefC1ERKS_=0x08e5e69c _ZN12CNodeFeatureC1ERKP16CConstituentNodeRKP12CFeatureNode=0x08e6a0e8 */
#include "CPatternType.h"

extern const char sourceFileExtFD[] __asm__("s_0986e0d4");
extern const char textInterruptedDescription[] __asm__("s_0986e0e0");
extern unsigned long long pendingFeatures __asm__("d_09a5b238");

class CPatternSpecRef;
class CPatType;
class CCsetType;

struct SPathNames {
    int count() const { return m_count; }
    const CHBString *&operator[](int index) __asm__("FUN_08e5f198");

    int m_count;
    int m_4[3];
};

struct SFeaturePath {
    int m_0[3];
    SPathNames m_names;
    int m_depth;
};

CConstituentNode *getNode(const CConstituentNode *node, const CHBString *name, int create) __asm__("FUN_08e5b1a8");
CConstituentNode *createNode(CConstituentNode *node, const CHBString *name, const CFeatureRef &value) __asm__("FUN_08e69ed4");
int isInPattern(CConstituentNode *owner, const CHBString *name) __asm__("FUN_08e6a990");
unsigned long long getFeatureMask(const CHBString *name) __asm__("FUN_08e72ccc");
CPatType *getPatType(CFeatureNode *type) __asm__("FUN_08e5eeec");
CCsetType *getCsetType(CFeatureNode *type) __asm__("FUN_08e5eec8");
CFeatureRef unifySpec(CPatType *type, const CPatternSpecRef &spec) __asm__("FUN_08e69908");
CFeatureRef unifySpec(CCsetType *type, const CPatternSpecRef &spec) __asm__("FUN_08e6b79c");
CFeatureRef makePatType(CConstituentNode *node, const CPatternSpecRef &spec) __asm__("FUN_08e69ae0");
CFeatureRef makeCsetType(CConstituentNode *node, const CPatternSpecRef &spec) __asm__("FUN_08e6b274");
void assignValue(CFeatureValueList *values, const CFeatureRef &value) __asm__("FUN_08e6da08");
void hbFail(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

struct SFufTypes {
    static SFufTypes *instance() __asm__("FUN_08e72610");
    const CFeatureRef &getTopType() const __asm__("FUN_08e5b976");
    const CFeatureRef &getBottomType() const __asm__("FUN_08e5b964");

    int m_0[15];
    int m_isInterrupted;
};

class CNodeFeature {
public:
    CNodeFeature(CConstituentNode *const &node, CFeatureNode *const &value);
    CNodeFeature(const CNodeFeature &other);

private:
    CConstituentNode *m_node;
    CFeatureNode *m_value;
};

struct SFeatureRoot {
    int m_0;
    CConstituentNode *m_node;
};

class CNodeStorage {
public:
    int count() __asm__("FUN_08e5e430");
    CConstituentNode *&operator[](int index) __asm__("FUN_08e5e8ec");
    void attach(CConstituentNode *root, const CHBString *name) __asm__("FUN_08e70524");
    CConstituentNode *getFirst() const { return m_first; }

private:
    int m_0[8];
    CConstituentNode *m_first;
    int m_36[6];
};

class CExtFD {
public:
    int assign(const CHBString *name, const CHBString *type) __asm__("FUN_08e69fec");
    CNodeFeature find(const CHBString *name) __asm__("FUN_08e6a10c");
    CConstituentNode *findNode(SFeaturePath *path) __asm__("FUN_08e6a34c");
    CConstituentNode *step(CConstituentNode *node, const CHBString *name, int *isStepped) __asm__("FUN_08e6a23c");
    CConstituentNode *create(const CHBString *name, const CFeatureRef &type) __asm__("FUN_08e6a490");

private:
    void initialize() __asm__("FUN_08e6fd10");
    int copyTo(const CHBString *name) __asm__("FUN_08e708d8");
    int assignType(const CHBString *name, const CHBString *type) __asm__("FUN_08e7079c");
    CConstituentNode *findPattern(CConstituentNode *node) __asm__("FUN_08e69f50");
    int search(int isFirst, const CFeatureRef &type, int *isFailed) __asm__("FUN_08e6fd8c");
    CConstituentNode *createFeature(const CHBString *name, const CFeatureRef &type) __asm__("FUN_08e6fc3c");

    int m_0;
    CNodeStorage m_storage;
    SFeatureRoot m_root;
    CFeatureRef m_value;
};

int CExtFD::assign(const CHBString *name, const CHBString *type)
{
    if (copyTo(name))
        return 1;
    CConstituentNode *owner = findPattern(0);
    if (owner && !isInPattern(owner, name)) {
        if (bottomTypeName == type)
            goto failed;
        if (!getNode(m_root.m_node, name, 0)) {
            m_storage.attach(createNode(m_root.m_node, name, SFufTypes::instance()->getBottomType()), name);
            return 1;
        }
    }
    if (assignType(name, type))
        return 1;
failed:
    if (pendingFeatures)
        hbAssertFailed(106, sourceFileExtFD);
    pendingFeatures |= getFeatureMask(name);
    return 0;
}

CNodeFeature CExtFD::find(const CHBString *name)
{
    if (!m_root.m_node)
        hbAssertFailed(198, sourceFileExtFD);
    if (SFufTypes::instance()->m_isInterrupted)
        hbFail(201, sourceFileExtFD, textInterruptedDescription);
    initialize();
    if (m_value->slot12())
        return CNodeFeature(m_root.m_node, 0);
    CConstituentNode *node = getNode(m_root.m_node, name, 0);
    CFeatureNode *value;
    if (node) {
        value = getFeatureEntry(node)->m_values.getValue().m_node;
    } else {
        node = createNode(m_root.m_node, name, SFufTypes::instance()->getTopType());
        value = SFufTypes::instance()->getTopType().m_node;
    }
    if (!value)
        hbAssertFailed(222, sourceFileExtFD);
    return CNodeFeature(node, value);
}

CConstituentNode *CExtFD::step(CConstituentNode *node, const CHBString *name, int *isStepped)
{
    if (!node)
        hbAssertFailed(329, sourceFileExtFD);
    if (getFeatureEntry(node)->m_values.getValue()->slot12()) {
        *isStepped = 0;
        return node;
    }
    *isStepped = 1;
    CConstituentNode *next = getNode(node, name, 1);
    if (!next) {
        CFeatureRef value = SFufTypes::instance()->getTopType();
        CConstituentNode *owner = findPattern(node);
        if (owner && !isInPattern(owner, name))
            value = SFufTypes::instance()->getBottomType().m_node;
        next = createNode(node, name, value);
    }
    return next;
}

CConstituentNode *CExtFD::findNode(SFeaturePath *path)
{
    if (!path)
        hbAssertFailed(310, sourceFileExtFD);
    int depth = path->m_depth;
    if (!depth)
        hbAssertFailed(312, sourceFileExtFD);
    CConstituentNode *node;
    if (depth == -1 || depth >= m_storage.count())
        node = m_storage.getFirst();
    else
        node = m_storage[m_storage.count() - depth];
    int isStepped = 1;
    for (int i = 0; i < path->m_names.count();) {
        node = step(node, path->m_names[i++], &isStepped);
        if (!isStepped)
            break;
    }
    return node;
}

CConstituentNode *CExtFD::create(const CHBString *name, const CFeatureRef &type)
{
    int isFailed = 0;
    CFeatureRef value = type;
    int isRoot = search(1, value, &isFailed);
    CConstituentNode *node;
    if (!isFailed) {
        if (isRoot)
            return m_root.m_node;
        if (!value->slot12()) {
            CConstituentNode *owner = findPattern(0);
            if (owner && !isInPattern(owner, name)) {
                if (value->slot11())
                    value = SFufTypes::instance()->getBottomType().m_node;
                else
                    isFailed = 1;
            }
        }
        if (!isFailed) {
            node = createFeature(name, value);
            if (!node)
                isFailed = 1;
        }
    }
    if (isFailed) {
        if (pendingFeatures)
            hbAssertFailed(158, sourceFileExtFD);
        pendingFeatures |= getFeatureMask(name);
        return 0;
    }
    return node;
}

CConstituentNode *addPattern(CConstituentNode *node, CFeatureNode *type, const CPatternSpecRef &spec) __asm__("FUN_08e6a638");
CConstituentNode *addPattern(CConstituentNode *node, CFeatureNode *type, const CPatternSpecRef &spec)
{
    if (!type)
        return node;
    CFeatureRef value(0);
    CPatType *pattern = getPatType(type);
    if (pattern) {
        value = unifySpec(pattern, spec).m_node;
    } else {
        if (!type->slot11())
            hbAssertFailed(245, sourceFileExtFD);
        value = makePatType(node, spec).m_node;
    }
    if (!value.m_node)
        return 0;
    if (!node)
        hbAssertFailed(254, sourceFileExtFD);
    assignValue(&getFeatureEntry(node)->m_values, value);
    return node;
}

CConstituentNode *addConstituentSet(CConstituentNode *node, CFeatureNode *type, const CPatternSpecRef &spec) __asm__("FUN_08e6a770");
CConstituentNode *addConstituentSet(CConstituentNode *node, CFeatureNode *type, const CPatternSpecRef &spec)
{
    if (!type)
        return node;
    CFeatureRef value(0);
    CCsetType *set = getCsetType(type);
    if (set) {
        value = unifySpec(set, spec).m_node;
    } else {
        if (!type->slot11())
            hbAssertFailed(245, sourceFileExtFD);
        value = makeCsetType(node, spec).m_node;
    }
    if (!value.m_node)
        return 0;
    if (!node)
        hbAssertFailed(254, sourceFileExtFD);
    assignValue(&getFeatureEntry(node)->m_values, value);
    return node;
}
