/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN11CFeatureRefD1Ev=0x08e5a73c */
#include "CPatternType.h"

class CPatternItem {
public:
    virtual ~CPatternItem();
    virtual CHBString describe() const;
    virtual void slot3();
    virtual int getKey() const;
};

class CPatternItemRef {
public:
    CPatternItemRef &operator=(CPatternItem *item) __asm__("FUN_08e66de0");
    CPatternItem *operator->() const { return m_item; }
    CPatternItem *get() const { return m_item; }

private:
    CPatternItem *m_item;
};

class CPatternItemTable {
public:
    void add(const CPatternItemRef &item) __asm__("FUN_08e68014");
    int insert(const int &key, const int &value) __asm__("FUN_08e67fd0");

private:
    int m_0[13];
    CPatternItemRef m_first;
};

struct CPatternElementList {
    int count() const { return m_count; }

    int m_count;
    int m_4[4];
};

void reserveElements(CPatternElementList &list, int amount) __asm__("FUN_08e682d4");
CPatternItem *&getElement(CPatternElementList &list, int index) __asm__("FUN_08e66d7c");
void appendElement(CPatternElementList &list, CPatternItem *const &element) __asm__("FUN_08e684fc");

struct SPatternElements {
    int m_0[3];
    CPatternElementList m_elements;
};

class CElementPattern {
public:
    void append(const CElementPattern *const &other) __asm__("FUN_08e68518");

private:
    int m_0[4];
    int m_amount;
    int m_20;
    SPatternElements *m_elements;
};

class CFeatureSlots {
public:
    int first() const __asm__("FUN_08c7c3fc");

private:
    int m_0[4];
};

class CFeatureStructure {
public:
    int getFirstFeature() const __asm__("FUN_08e6eebc");

private:
    int m_0[11];
    CFeatureSlots m_features;
};

class CMarkedQueue {
public:
    void removeFirst() __asm__("FUN_08e6f378");
    void remove(unsigned amount) __asm__("FUN_08e6f390");
};

struct SPatternPart {
    int m_0;
    CFeatureRef m_value;
};

class CPatternParts {
public:
    SPatternPart &operator[](int index) __asm__("FUN_08e5e830");

    int m_count;
};

class CPatternPartOwner {
public:
    void collectValues(CFeatureValueList &values) const __asm__("FUN_08e6ffdc");

private:
    int m_0;
    CPatternParts *m_parts;
};

void appendValue(CFeatureValueList &values, const CFeatureRef &value) __asm__("FUN_08e5c534");

void CPatternItemTable::add(const CPatternItemRef &item)
{
    if (!m_first.get())
        m_first = item.get();
    int amount = 0;
    insert(item->getKey(), amount);
}

void CElementPattern::append(const CElementPattern *const &other)
{
    int total = m_amount + other->m_amount;
    reserveElements(m_elements->m_elements, total);
    int amount = other->m_elements->m_elements.count();
    for (int i = 0; i < amount; i++) {
        CPatternItem *&element = getElement(other->m_elements->m_elements, i);
        appendElement(m_elements->m_elements, element);
    }
}

int CFeatureStructure::getFirstFeature() const
{
    int first;
    CFeatureRef value = getFeatureEntry((const CConstituentNode *)this)->m_values.getValue();
    if (value->slot6())
        first = m_features.first();
    else
        first = 0;
    return first;
}

void CMarkedQueue::remove(unsigned amount)
{
    while (amount--)
        removeFirst();
}

void CPatternPartOwner::collectValues(CFeatureValueList &values) const
{
    for (int i = 1; i < m_parts->m_count; i++)
        appendValue(values, (*m_parts)[i].m_value);
}
