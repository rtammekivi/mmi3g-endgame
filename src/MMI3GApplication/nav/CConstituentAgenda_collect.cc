/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CFeatureNodeRefC1EP12CFeatureNode=0x08e5ac24 _ZN15CFeatureNodeRefD1Ev=0x08e5a73c _Znwj=0x0807e738 __movstrSI12_i4=0x0804d180 _ZN15CFeatureVisitedC1Ev=0x0810f770 _ZN15CFeatureVisitedD1Ev=0x08111b6c _ZN14CFeatureIdListC1Ev=0x08099b5c _ZN14CFeatureIdListD1Ev=0x080728e0 _ZN16CFeatureIteratorC1EP8CFeature=0x08e5b420 _ZN16CFeatureIteratorD1Ev=0x08e6ee88 _ZN16CConstituentItemC1EP8CFeaturePvi=0x08e5ebe6 _ZN16CConstituentPathC1Ev=0x08e727a8 */
#include "grammarFeatures.h"

extern const char traversorFile[] __asm__("s_0986d7e4");
extern CGrammarSymbol *const constituentFeature __asm__("d_09d115c4");
extern CGrammarSymbol *const alternativesFeature __asm__("d_09d115ac");
extern CGrammarSymbol *const phraseFeature __asm__("d_09d115a4");

int isOpenConstituent(CFeature *feature) __asm__("FUN_08e5eca0");
int isTypedConstituent(CFeature *feature) __asm__("FUN_08e5ed00");

class CConstituentItem {
public:
    CConstituentItem(CFeature *feature, void *order, int state);

private:
    CFeature *m_feature;
    void *m_order;
    int m_state;
};

class CConstituentItemList {
public:
    void append(const CConstituentItem &item) __asm__("FUN_08e5fc34");

private:
    int m_0[6];
};

class CFeatureVisited {
public:
    CFeatureVisited();
    ~CFeatureVisited();
    int &operator[](int index) __asm__("FUN_08113974");
    void resize(int count, const int &fill) __asm__("FUN_083487d4");

private:
    int m_0[4];
};

class CFeatureIdList {
public:
    CFeatureIdList();
    ~CFeatureIdList();
    void reserve(int count) __asm__("FUN_0806de0c");
    void append(const int &id) __asm__("FUN_0806dfe8");
    const int &first() const __asm__("FUN_080d91c8");
    void removeFirst() __asm__("FUN_080d91e0");

    int m_count;

private:
    int m_4[3];
};

class CFeatureArray {
public:
    CFeature *const &at(int index) const __asm__("FUN_08e5f1cc");
};

class CFeatureSequence {
public:
    virtual ~CFeatureSequence();
    virtual int handle2();
    virtual int count() const;

    CFeatureArray m_features;
};

CFeatureSequence *featureSequence(CFeatureNode *node) __asm__("FUN_08e5ef10");

class CConstituentOrder {
public:
    void *order(int depth, CFeature *root) __asm__("FUN_08e5ef34");
};

class CConstituentCollector {
public:
    void add(CFeatureCell *cell, CFeature *feature, int depth) __asm__("FUN_08e5fc50");
    int addAll(CFeatureNode *node, CFeatureVisited &visited) __asm__("FUN_08e5fcc8");

private:
    int m_0;
    CFeature **m_root;
    CConstituentItemList *m_items;
};

void CConstituentCollector::add(CFeatureCell *cell, CFeature *feature, int depth)
{
    if (!cell)
        hbAssertFailed(335, traversorFile);
    cell->m_references++;
    void *order = ((CConstituentOrder *)this)->order(depth, *m_root);
    CConstituentItemList *items = m_items;
    items->append(CConstituentItem(feature, order, 0));
}

int CConstituentCollector::addAll(CFeatureNode *node, CFeatureVisited &visited)
{
    CFeatureSequence *features = featureSequence(node);
    int added = 0;
    for (int i = 0; i < features->count(); i++) {
        CFeature *feature = features->m_features.at(i);
        CFeatureCell *cell = feature->cell();
        if (visited[cell->id()] == 0) {
            visited[cell->id()] = 1;
            if (cell->m_references == 0) {
                if (isTypedConstituent(feature)) {
                    add(cell, feature, feature->depth());
                    added++;
                }
            }
        }
    }
    return added;
}

class CConstituentPath {
public:
    CConstituentPath();
    void reserve(int count) __asm__("FUN_08e5f5f4");
    void append(CGrammarSymbol *const &name) __asm__("FUN_08e5c534");
    CGrammarSymbol *const &at(int index) const __asm__("FUN_08e5f198");

    int m_count;

private:
    int m_4[3];
};

CConstituentPath *extendPath(int, CFeature *feature, const CConstituentPath *path) __asm__("FUN_08e5f828");

CConstituentPath *extendPath(int, CFeature *feature, const CConstituentPath *path)
{
    if (!feature)
        hbAssertFailed(348, traversorFile);
    if (!path)
        hbAssertFailed(349, traversorFile);
    CConstituentPath *extended = new CConstituentPath;
    extended->reserve(path->m_count + 1);
    for (int i = 0; i < path->m_count; i++)
        extended->append(path->at(i));
    CGrammarSymbol *name = feature->m_name;
    extended->append(name);
    return extended;
}
