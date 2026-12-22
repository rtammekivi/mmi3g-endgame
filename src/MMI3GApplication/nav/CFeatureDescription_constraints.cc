/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CFeatureNodeRefC1EP12CFeatureNode=0x08e5ac24 _ZN15CFeatureNodeRefC1ERKS_=0x08e5e69c _ZN15CFeatureNodeRefD1Ev=0x08e5a73c  */
#include "grammarFeatures.h"

extern const char featureFile[] __asm__("s_0986d7d8");

class CFeatureStore {
public:
    static CFeatureStore *instance() __asm__("FUN_08e72610");
    const CFeatureNodeRef &emptyNode() __asm__("FUN_08e5b976");
};

class CFeatureStack {
public:
    CFeature *top() const __asm__("FUN_08e5e880");
    int count() const __asm__("FUN_08e5e430");
    CFeature *const &at(int index) const __asm__("FUN_08e5e8ec");

private:
    int m_0[8];
};

class CFeaturePath {
public:
    int m_0[4];
};

class CFeatureName {
public:
    int m_0[3];
    CGrammarSymbol *m_name;
};

class CFeatureTarget {
public:
    int m_0[3];
};

class CFeatureReference : public CFeatureTarget, public CFeaturePath {
public:
    int m_level;
};

CFeature *findPath(CFeature *feature, const CFeaturePath *path, int options) __asm__("FUN_08e6e87c");

class CFeatureLeft {
public:
    const CFeatureName *name() const __asm__("FUN_08e5e494");
    const CFeatureReference *reference() const __asm__("FUN_08e5e40c");
};

struct SFeatureConstraint {
    CFeatureLeft *m_left;
    CFeatureNodeRef m_value;
};

class CFeatureConstraintArray {
public:
    const SFeatureConstraint &at(int index) const __asm__("FUN_08e5e904");

    int m_count;
};

class CFeatureConstraints {
public:
    int m_0[3];
    CFeatureConstraintArray m_items;
};

class CFeatureRule {
public:
    int m_0[12];
    CFeatureConstraints *m_constraints;
};

class CFeatureRuleEntry {
public:
    int m_0[18];
    CFeatureRule *m_rule;
};

class CFeatureDescription {
public:
    int applyConstraints(const CFeatureRuleEntry *entry, CFeature *feature) __asm__("FUN_08e5e93c");

private:
    int m_0;
    CFeatureStack m_stack;
    CFeature *m_root;
};

int CFeatureDescription::applyConstraints(const CFeatureRuleEntry *entry, CFeature *feature)
{
    if (!entry)
        hbAssertFailed(131, featureFile);
    if (!feature)
        hbAssertFailed(132, featureFile);
    if (feature != m_stack.top())
        hbAssertFailed(133, featureFile);
    const CFeatureConstraints *constraints = entry->m_rule->m_constraints;
    if (!constraints)
        return 1;
    for (int i = 0; i < constraints->m_items.m_count; i++) {
        const CFeatureLeft *left = constraints->m_items.at(i).m_left;
        CFeature *target = 0;
        const CFeatureName *name = left->name();
        if (name)
            target = feature->find(name->m_name, 0);
        else {
            const CFeatureReference *reference = left->reference();
            if (!reference)
                hbAssertFailed(152, featureFile);
            int depth = reference->m_level;
            CFeature *base;
            int level;
            if (depth == 0)
                level = 1;
            else
                level = depth;
            if (level == -1 || level >= m_stack.count())
                base = m_root;
            else
                base = m_stack.at(m_stack.count() - level);
            if (base)
                target = findPath(base, reference, 0);
        }
        CFeatureNodeRef value = target ? target->value() : CFeatureNodeRef(CFeatureStore::instance()->emptyNode());
        if (!value->isComplex())
            return 0;
        CFeatureNodeRef result = constraints->m_items.at(i).m_value->unify(value, 0, 0);
        if (!result.get())
            return 0;
    }
    return 1;
}
