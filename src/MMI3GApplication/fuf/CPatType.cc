/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZN11CFeatureRefC1EP12CFeatureNode=0x08e5ac24 _ZN11CFeatureRefC1ERKS_=0x08e5e69c _ZN11CFeatureRefD1Ev=0x08e5a73c _ZN8CPatTypeC1ERKS_S1_=0x08e692d4 _ZN9CCsetTypeC1ERKS_S1_=0x08e6b014 */
#include "CPatternType.h"

extern const char sourceFilePatternType[] __asm__("s_0986e014");
extern const char sourceFileCsetType[] __asm__("s_0986e258");
extern const char sourceFileNodePair[] __asm__("s_0986e3d0");

class CPattern;
extern CPattern *currentPattern __asm__("d_09a5b22c");
extern CPattern *currentSet __asm__("d_09a5b228");

class CPatternTable {
public:
    CHBString describe() const __asm__("FUN_08e6bd14");

private:
    int m_0;
};

struct SPatternHead {
    virtual ~SPatternHead();
};

class CPatType : public SPatternHead, public CFufNode {
public:
    CPatType(const CPatType &first, const CPatType &second);
    CHBString describePattern() const __asm__("FUN_08e66b90");
    CFeatureRef combine(const CPatType &other) const __asm__("FUN_08e694f4");

private:
    int m_16[4];
    CPatternTable m_table;
    int m_36[41];
    CPattern *m_pattern;
    int m_204;
};

class CSetBase {
public:
    virtual ~CSetBase();
    CHBString describe() const __asm__("FUN_08e728d8");
};

class CCsetType : public SPatternHead, public CFufNode, public CSetBase {
public:
    CCsetType(const CCsetType &first, const CCsetType &second);
    CHBString describeSet() const __asm__("FUN_08e6abec");
    CFeatureRef combine(const CCsetType &other) const __asm__("FUN_08e6b0a0");

private:
    int m_20[5];
    CPattern *m_pattern;
};

struct SNameTable {
    int m_0[3];
    CTypeInfoSet m_table;
};

struct CConstituentSet {
    int m_0[3];
    int m_length;
    const SNameTable *m_names;
};

CFufNode *findPatternNode(const CConstituentNode *node, int length, int isNumbered) __asm__("FUN_08e661a0");
int isNameKnown(const CConstituentSet *type, const CHBString *name) __asm__("FUN_08e6a990");
CHBString describeSet(const CConstituentSet *set, const CConstituentNode *node) __asm__("FUN_08e6c00c");
CFeatureRef getPatternValue(const CConstituentNode *node) __asm__("FUN_08e6cbac");
int isPlainNode(const CConstituentNode *node, int (*check)(const CConstituentNode *node)) __asm__("FUN_08e6caf8");
int isPatternNode(const CConstituentNode *node) __asm__("FUN_08e6c4c4");

CHBString CPatType::describePattern() const
{
    if (!m_pattern)
        hbAssertFailed(783, sourceFilePatternType);
    currentPattern = m_pattern;
    return m_table.describe();
}

CFeatureRef CPatType::combine(const CPatType &other) const
{
    return CFeatureRef((CFeatureNode *)(CFufNode *)new CPatType(other, *this));
}

CHBString CCsetType::describeSet() const
{
    if (!m_pattern)
        hbAssertFailed(419, sourceFileCsetType);
    currentSet = m_pattern;
    return CSetBase::describe();
}

CFeatureRef CCsetType::combine(const CCsetType &other) const
{
    return CFeatureRef((CFeatureNode *)(CFufNode *)new CCsetType(other, *this));
}

int isNameKnown(const CConstituentSet *type, const CHBString *name)
{
    int isKnown = 0;
    if (pathSetName == name || constituentSetName == name || patternSetName == name
        || type->m_names->m_table.contains(name))
        isKnown = 1;
    return isKnown;
}

CHBString describeSet(const CConstituentSet *set, const CConstituentNode *node)
{
    return findPatternNode(node, set->m_length, 1)->describe();
}

CFeatureRef getPatternValue(const CConstituentNode *node)
{
    if (!node)
        hbAssertFailed(208, sourceFileNodePair);
    if (isPlainNode(node, isPatternNode))
        return CFeatureRef(0);
    return getFeatureEntry(node)->m_values.getValue();
}
