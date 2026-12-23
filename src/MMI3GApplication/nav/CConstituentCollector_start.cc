/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CFeatureNodeRefC1EP12CFeatureNode=0x08e5ac24 _ZN15CFeatureNodeRefC1ERKS_=0x08e5e69c _ZN15CFeatureNodeRefD1Ev=0x08e5a73c _ZN15CFeatureVisitedC1Ev=0x0810f770 _ZN15CFeatureVisitedD1Ev=0x08111b6c _ZN14CFeatureIdListC1Ev=0x08099b5c _ZN14CFeatureIdListD1Ev=0x080728e0 _ZN16CFeatureIteratorC1EP8CFeature=0x08e5b420 _ZN16CFeatureIteratorD1Ev=0x08e6ee88 */
#include "grammarFeatures.h"

extern CGrammarSymbol *const constituentFeature __asm__("d_09d115c4");
extern CGrammarSymbol *const alternativesFeature __asm__("d_09d115ac");
extern CGrammarSymbol *const phraseFeature __asm__("d_09d115a4");

int isOpenConstituent(CFeature *feature) __asm__("FUN_08e5eca0");
int isTypedConstituent(CFeature *feature) __asm__("FUN_08e5ed00");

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

class CFeatureEntryPosition {
public:
    CGrammarSymbol *name() const __asm__("FUN_08e7121c");

    int m_0;
    CFeature *m_feature;
    int m_8;
};

class CFeatureIterator {
public:
    CFeatureIterator(CFeature *feature);
    ~CFeatureIterator();
    int isAtEnd() const __asm__("FUN_08e5b20a");
    void next() __asm__("FUN_08e6f114");

    int m_0[7];
    CFeatureEntryPosition m_position;
};

class CFeatureStoreData {
public:
    int featureCount() __asm__("FUN_08e5d9a8");
};

CFeatureStoreData *featureStore(CFeature *feature) __asm__("FUN_08e5ec64");
CFeatureNode *alternativesNode(CFeatureNode *node) __asm__("FUN_08e5eec8");
int hasNoAlternatives(CFeatureNode *node) __asm__("FUN_08e5ec50");

class CFeatureList;
CFeatureList *phraseList(CFeatureNode *node) __asm__("FUN_08e5eeec");
void startList(CFeatureListIterator *iterator, CFeatureList *list) __asm__("FUN_08e66630");
CFeatureNode *phraseItem(const CFeatureListIterator *iterator) __asm__("FUN_08e5ec90");

class CConstituentCollector {
public:
    int start() __asm__("FUN_08e5fe10");

private:
    void add(CFeatureCell *cell, CFeature *feature, int depth) __asm__("FUN_08e5fc50");
    int addAll(CFeatureNode *node, CFeatureVisited &visited) __asm__("FUN_08e5fcc8");
    void addNamed(CFeatureCell *cell, CFeature *feature, CGrammarSymbol *name) __asm__("FUN_08e5fd98");

    CFeature **m_feature;
};

int CConstituentCollector::start()
{
    int added = 0;
    CFeatureVisited visited;
    visited.resize(featureStore(*m_feature)->featureCount(), 0);
    CFeature *alternatives = (*m_feature)->find(alternativesFeature, 0);
    if (alternatives) {
        CFeatureNode *node = alternativesNode(alternatives->value().get());
        if (node) {
            if (hasNoAlternatives(node))
                return 0;
            added = addAll(node->features(), visited);
            if (node->features()->count())
                return added;
        }
    }
    CFeatureIdList skipped;
    skipped.reserve(100);
    {
        CFeatureIterator features(*m_feature);
        while (!features.isAtEnd()) {
            CFeature *const &item = features.m_position.m_feature;
            CFeature *feature = item;
            CFeatureCell *cell = feature->cell();
            if (visited[cell->id()] == 0) {
                visited[cell->id()] = 1;
                if (cell->m_references == 0) {
                    if (isOpenConstituent(feature->find(constituentFeature, 0))) {
                        addNamed(cell, feature, features.m_position.name());
                        added++;
                    } else
                        skipped.append(cell->id());
                }
            }
            features.next();
        }
    }
    while (skipped.m_count != 0) {
        visited[skipped.first()] = 0;
        skipped.removeFirst();
    }
    CFeature *phrase = (*m_feature)->find(phraseFeature, 0);
    if (phrase) {
        CFeatureList *list = phraseList(phrase->value().get());
        if (list) {
            CFeatureListIterator items;
            startList(&items, list);
            while (!items.isAtEnd()) {
                CFeature *feature = (CFeature *)phraseItem(&items)->isComplex();
                CFeatureCell *cell = feature->cell();
                if (visited[cell->id()] == 0) {
                    visited[cell->id()] = 1;
                    if (cell->m_references == 0 && isTypedConstituent(feature)) {
                        add(cell, feature, feature->depth());
                        added++;
                    }
                }
                items.next();
            }
        }
    }
    return added;
}
