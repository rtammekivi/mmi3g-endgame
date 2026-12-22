/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CFeatureNodeRefC1EP12CFeatureNode=0x08e5ac24 _ZN15CFeatureNodeRefD1Ev=0x08e5a73c _ZN23CFeatureCounterIteratorC1EPK15CFeatureCounter=0x08e5dfb2 */
#pragma interface
#include "grammarFeatures.h"

extern const char featureFile[] __asm__("s_0986d7d8");
extern CGrammarSymbol *const headFeature __asm__("d_09d115a0");
extern CGrammarSymbol *const slashFeature __asm__("d_09d115dc");

class CFeatureStore {
public:
    static CFeatureStore *instance() __asm__("FUN_08e72610");
    void setCurrent(int current) __asm__("FUN_08e72704");
    int emptyState() __asm__("FUN_08e5b964");

    int m_0[7];
    int m_generation;
};

void setGeneration(int *generation, int value) __asm__("FUN_08e72258");

class CFeatureStack {
public:
    void clear() __asm__("FUN_08e6f378");
    void restart(CFeature *feature, CGrammarSymbol *name) __asm__("FUN_08e70524");

private:
    int m_0[8];
};

class CFeatureReference {
public:
    CFeature *feature() const __asm__("FUN_08e6a728");
    CFeatureNodeRef value() const __asm__("FUN_08e5e5bc");
};

CFeatureNodeRef CFeatureReference::value() const
{
    CFeature *target = feature();
    if (!target)
        return CFeatureNodeRef(0);
    return target->value();
}

class CFeatureArgument {
public:
    CFeatureNodeRef &node() __asm__("FUN_08e5e480");
};

int assignNode(CFeatureNodeRef &node, const CFeatureNodeRef &value) __asm__("FUN_08e6c348");

class CFeatureArgumentList {
public:
    CFeature *const &at(int index) const __asm__("FUN_08e5e77c");

    int m_count;
};

class CFeatureDescription {
public:
    void reset(int keepsState) __asm__("FUN_08e5e4ec");
    int unify(CFeatureArgument *argument, const CFeatureNodeRef &value) __asm__("FUN_08e5e608");
    void pop(const int *count) __asm__("FUN_08e5e6b8");
    void addSlashes(const CFeatureArgumentList *arguments) __asm__("FUN_08e5e7b0");

private:
    void pop() __asm__("FUN_08e5e444");
    int add(CFeature *feature, CGrammarSymbol *name) __asm__("FUN_08e70964");

    int m_0;
    CFeatureStack m_stack;
    CFeature *m_root;
};

void CFeatureDescription::reset(int keepsState)
{
    if (!m_root)
        hbAssertFailed(42, featureFile);
    CFeatureStore *store = CFeatureStore::instance();
    store->setCurrent(0);
    m_stack.clear();
    if (keepsState) {
        m_root->release();
        setGeneration(&store->m_generation, 0);
    } else {
        setGeneration(&store->m_generation, 0);
        CFeatureCell *cell = m_root->cell();
        cell->set(store->emptyState());
        m_root->release();
    }
    m_stack.restart(m_root, headFeature);
    setGeneration(&store->m_generation, 0);
}

int CFeatureDescription::unify(CFeatureArgument *argument, const CFeatureNodeRef &value)
{
    if (!argument)
        hbAssertFailed(115, featureFile);
    if (!argument->node().get())
        hbAssertFailed(116, featureFile);
    CFeatureNodeRef result = argument->node()->unify(value, 0, 0);
    if (result.get())
        return 1;
    return assignNode(argument->node(), value);
}

void CFeatureDescription::pop(const int *count)
{
    if (!count)
        return;
    for (int i = *count; i != 0; i--)
        pop();
}

void CFeatureDescription::addSlashes(const CFeatureArgumentList *arguments)
{
    if (!arguments)
        return;
    for (int i = 0; i < arguments->m_count; i++) {
        if (add(arguments->at(i), slashFeature) != 1)
            hbAssertFailed(191, featureFile);
    }
}

class CFeatureCounter;

class CFeatureCounterIterator {
public:
    CFeatureCounterIterator(const CFeatureCounter *counter);
    int isAtEnd() const __asm__("FUN_08e5dfe8");
    void *current() const __asm__("FUN_08e5dffc");
    void next() __asm__("FUN_08e5dfc4");

private:
    int m_0;
};

class CGrammarEntry {
public:
    void compile() __asm__("FUN_08e613a8");
};

CGrammarEntry *grammarEntry(void *position) __asm__("FUN_08e5e00c");

class CGrammarEntryList {
public:
    void append(CGrammarEntry *const &entry) __asm__("FUN_08e5e2d4");
    CGrammarEntry *const &at(int index) const __asm__("FUN_08e5e0e8");

    int m_count;
    int m_4[3];
};

class CGrammarIndex {
public:
    void compile() __asm__("FUN_08e5e2f0");

private:
    int m_0[14];
    const CFeatureCounter *m_entries;
    int m_60[11];
    CGrammarEntryList m_compiled;
    int m_isChanged;
};

void CGrammarIndex::compile()
{
    if (m_isChanged) {
        m_isChanged = 0;
        for (CFeatureCounterIterator iterator(m_entries); !iterator.isAtEnd(); iterator.next()) {
            CGrammarEntry *entry = grammarEntry(iterator.current());
            if (entry) {
                entry->compile();
                m_compiled.append(entry);
            }
        }
    } else {
        const CGrammarEntryList &compiled = m_compiled;
        for (int i = 0; i < compiled.m_count; i++)
            compiled.at(i)->compile();
    }
}
