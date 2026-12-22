/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN11CFeatureRefD1Ev=0x08e5a73c */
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
    void attach(CConstituentNode *root, void *target) __asm__("FUN_08e70524");

private:
    int m_0[15];
};

class CFeatureHandle {
public:
    CFeatureHandle &operator=(CFeatureNode *node) __asm__("FUN_08e62ff0");
    CFeatureNode *operator->() const { return m_node; }
    CFeatureNode *get() const { return m_node; }

private:
    CFeatureNode *m_node;
};

struct SFufState {
    static SFufState *instance() __asm__("FUN_08e72610");

    int m_0[15];
    int m_isInterrupted;
};

void hbFail(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

class CBareFD {
public:
    void initialize() __asm__("FUN_08e6fd10");
    CConstituentNode *find(const CHBString *name, int create) __asm__("FUN_08e6ff5c");
    int copyTo(void *target) __asm__("FUN_08e708d8");
    CConstituentNode *findPattern(CConstituentNode *node) __asm__("FUN_08e69f50");
    int search(int isFirst, int create, int *isFailed) __asm__("FUN_08e6fd8c");
    CConstituentNode *create(const CHBString *name, int create) __asm__("FUN_08e6fc3c");

private:
    int m_0;
    CNodeStorage m_storage;
    SFeatureRoot m_root;
    CFeatureHandle m_value;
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

CConstituentNode *CBareFD::find(const CHBString *name, int isCreated)
{
    CConstituentNode *node = 0;
    int isFailed = 0;
    int isRoot = search(1, isCreated, &isFailed);
    if (!isFailed) {
        if (isRoot)
            return m_root.m_node;
        if (!m_value->slot6())
            hbAssertFailed(473, sourceFileBareFD);
        node = create(name, isCreated);
    }
    return node;
}

int CBareFD::copyTo(void *target)
{
    if (SFufState::instance()->m_isInterrupted)
        hbFail(312, sourceFileBareFD, textInterruptFail);
    initialize();
    if (!m_value->slot12() && m_value->slot6())
        return 0;
    m_storage.attach(m_root.m_node, target);
    return 1;
}
