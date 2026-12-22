/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _Znaj=0x0807e760 memset=0x0804b7cc _ZN12CPatternPartC1ERKS_=0x08e668a6 _ZN12CPatternPartD1Ev=0x08e668c4 _ZN10CIndexListC1Ev=0x0810f770 */
#include "CPatternType.h"

void *operator new[](unsigned size) throw();
extern "C" void *memset(void *target, int value, unsigned size);

extern const char sourceFilePatternType[] __asm__("s_0986e014");

class CIndexList {
public:
    CIndexList();
    void resize(int count, const int &fill) __asm__("FUN_083487d4");
    int &operator[](int index) __asm__("FUN_08113974");

private:
    int m_0[4];
};

const CHBString *getFeature(const CConstituentNode *node) __asm__("FUN_08e65510");

class CFeatureTable {
public:
    const CHBString *getKey(int position) const __asm__("FUN_08e674f0");
    int next(int position) const __asm__("FUN_08c7bd84");
    int contains(const CHBString *key) const { return seek(key) != 0; }

private:
    int seek(const CHBString *key) const __asm__("FUN_08c7bd40");

    int m_0[16];
};

struct SFeatureTableSize {
    int m_64[3];
    int m_amount;
};

class CFeatureIndexTable : public CFeatureTable {
public:
    void mark(const CConstituentNode *node, int index) __asm__("FUN_08e67144");
    CIndexList *&operator[](const CHBString *const &key) __asm__("FUN_08e6712c");
    CIndexList *&at(int position) __asm__("FUN_08e66fe0");
    CIndexList *getIndices(int position) { return at(position); }

private:
    SFeatureTableSize m_size;
};

class CPatternElement {
public:
    virtual ~CPatternElement();
    virtual CHBString describe() const;
    virtual void slot3();
    virtual const CConstituentNode *getNode() const;
};

class CPatternElements {
public:
    CPatternElement *&operator[](int index) __asm__("FUN_08e665a0");
    int count() const { return m_count; }

private:
    int m_count;
};

struct SPatternPart {
    int m_0[3];
    CPatternElements m_elements;
};

class CPatternPart {
public:
    CPatternPart(const CPatternPart &other);
    ~CPatternPart();
    SPatternPart *operator->() const { return m_part; }

private:
    SPatternPart *m_part;
};

class CPatternParts {
public:
    CPatternPart &operator[](int index) __asm__("FUN_08e66d7c");

private:
    int m_count;
};

struct SPattern {
    int m_0[3];
    CPatternParts m_parts;
};

class CFeatureCountTable : public CFeatureTable {
public:
    void collect(SPattern *pattern, int amount) __asm__("FUN_08e67354");
    void count(const CConstituentNode *node, int index) __asm__("FUN_08e6728c");
    void add(CFeatureIndexTable &table, int first, int last) __asm__("FUN_08e67508");
    int *&operator[](const CHBString *const &key) __asm__("FUN_08e67274");

private:
    SFeatureTableSize m_size;
};

struct CKey {
    CKey(const CHBString *key) : m_key(key) {}
    operator const CHBString *const &() const { return m_key; }

    const CHBString *m_key;
};

void CFeatureIndexTable::mark(const CConstituentNode *node, int index)
{
    if (!node)
        hbAssertFailed(148, sourceFilePatternType);
    CKey key(getFeature(node));
    int isKnown = contains(key);
    if (!isKnown) {
        CIndexList *indices = new CIndexList;
        indices->resize(m_size.m_amount, 0);
        (*indices)[index] = 1;
        (*this)[key] = indices;
    } else {
        (*(*this)[key])[index] = 1;
    }
}

void CFeatureCountTable::count(const CConstituentNode *node, int index)
{
    if (!m_size.m_amount)
        hbAssertFailed(248, sourceFilePatternType);
    if (!node) {
        hbAssertFailed(249, sourceFilePatternType);
        return;
    }
    const CHBString *key = getFeature(node);
    if (!contains(key)) {
        int *counts = new int[m_size.m_amount];
        memset(counts, 0, m_size.m_amount * sizeof(int));
        counts[index] = 1;
        (*this)[key] = counts;
    } else {
        (*this)[key][index]++;
    }
}

void CFeatureCountTable::collect(SPattern *pattern, int amount)
{
    if (!pattern)
        hbAssertFailed(215, sourceFilePatternType);
    m_size.m_amount = amount;
    for (int i = 0; i < m_size.m_amount; i++) {
        CPatternPart part = pattern->m_parts[i];
        for (int j = 0; j < part->m_elements.count(); j++)
            count(part->m_elements[j]->getNode(), i);
    }
}

void CFeatureCountTable::add(CFeatureIndexTable &table, int first, int last)
{
    for (int position = first; ((position != last) & (position != 0)) != 0; position = table.next(position)) {
        int *counts = (*this)[table.getKey(position)];
        CIndexList *indices = table.at(position);
        for (int i = 0; i < m_size.m_amount; i++) {
            if ((*indices)[i])
                counts[i]++;
        }
    }
}
