/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZTV8CPatType=0x0986dec8 _ZN12CPatternHeadC2Ev=0x08e6693c _ZN9CTypeNodeC2Ev=0x08e735c0 _ZN14CPatternSourceC1EP14SPatternSource=0x08e66960 _ZN14CPatternSourceD1Ev=0x08e6697c _ZN13CPatternTableC1EPv=0x08e77d60 _ZN12CPatternTextC1Ev=0x08e66ed0 _ZN12CPatternRowsC1Ev=0x08e669e0 _ZN14CPatternStatesC1Ev=0x08e66a34 _ZN8CPatTypeC1EP8CPatternRK15CPatternSpecRef=0x08e699b8 _ZN8CPatTypeC1EP8CPatternPS_=0x08e692d4 _ZN8CPatTypeC1EPS_RK15CPatternSpecRef=0x08e697ac _ZN8CPatTypeC1EPS_RK11CPatTypeRef=0x08e6954c _ZN13CPatternNodesC1Ei=0x08e6be84 _ZN16CPatternNodesRefC1EP13CPatternNodes=0x08e66a6c _ZN16CPatternNodesRefD1Ev=0x08e668c4 _ZN15CPatternItemRefC1EP12CPatternItem=0x08e6688c _ZN15CPatternItemRefD1Ev=0x08e66738 _ZN16CPatternNodeItemC1EPK16CConstituentNode=0x08e667d8 _ZN14SPatternSourceC1ERK16CPatternNodesRef=0x08e68580 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CFeatureRefC1EP12CFeatureNode=0x08e5ac24 _ZN11CFeatureRefC1ERKS_=0x08e5e69c _ZN11CFeatureRefD1Ev=0x08e5a73c _ZN11CPatTypeRefC1EP8CPatType=0x08e60a28 _ZN11CPatTypeRefD1Ev=0x08e60970 _ZN14CPatternSubsetC1EPK13SPatternMatchii=0x08e67e40 _ZN10CIndexListC2Ev=0x08099b5c _ZN14CFeatureStringC1Ev=0x08e71b30 _ZN14CFeatureStringD1Ev=0x08e66af8 _ZN16CFeatureValueRefC1EP13CFeatureValue=0x08e5b9fc _ZN16CFeatureValueRefD1Ev=0x08e5ba18 _ZN13CFeatureValueC1EP8CFufNode=0x08e71c4c _ZN17CFeatureStringRefC1EP14CFeatureString=0x08e5c0a4 _ZN17CFeatureStringRefD1Ev=0x08e5c0c0 */
#include "CUnifiableTypes.h"

void *operator new[](unsigned size) throw();

extern int isPatternEmpty __asm__("d_09a5b224");
extern const char sourceFilePatternType[] __asm__("s_0986e014");

class CHBTraceInfo;
extern const CHBTraceInfo typeUnificationTrace __asm__("d_09d114bc");
extern const CHBTraceInfo patternUnificationTrace __asm__("d_09d114c8");

class CHBTrace {
public:
    CHBTrace(const CHBTraceInfo *info);
    ~CHBTrace();

private:
    int m_0;
};

class CIndexList {
public:
    CIndexList();
    void append(const int &index) __asm__("FUN_0806dfe8");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CPatternSubset : public CIndexList {
public:
    CPatternSubset(const SPatternMatch *matches, int unused, int amount);

private:
    int m_amount;
    int m_first;
    int m_last;
    int m_isReported;
};

class CConstituentSet;
class CNamedPatterns;

class CFeatureValue {
public:
    CFeatureValue(CFufNode *node);

private:
    int m_0[8];
};

class CFeatureValueRef {
public:
    CFeatureValueRef(CFeatureValue *value);
    ~CFeatureValueRef();
    CFeatureValueRef &operator=(CFeatureValue *value) __asm__("FUN_08e5c728");

private:
    CFeatureValue *m_value;
};

class CFeatureValues {
public:
    void reserve(int amount) __asm__("FUN_08e67c3c");
    void append(const CFeatureValueRef &value) __asm__("FUN_08e5c944");

private:
    int m_0[5];
};

class CFeatureString {
public:
    CFeatureString();
    ~CFeatureString();
    void addReference() { m_references++; }

private:
    int m_0;
    int m_references;
    int m_8;

public:
    CFeatureValues m_values;
};

class CFeatureStringRef {
public:
    CFeatureStringRef(CFeatureString *text);
    ~CFeatureStringRef();

private:
    CFeatureString *m_text;
};

class CPatternNodeItem : public CPatternItem {
public:
    CPatternNodeItem(const CConstituentNode *node);

private:
    int m_4[3];
};

CFufNode *getSpecNode(CFufNode *node) __asm__("FUN_08e66ac8");
const CConstituentNode *findSetNode(CConstituentSet *set, CFufNode *node) __asm__("FUN_08e6a414");
struct SNodePath {
    int m_0;
};

struct SFeaturePathHead {
    int m_0[3];
};

struct SFeaturePath : public SFeaturePathHead, public SNodePath {
};

SFeaturePath *getPath(const CConstituentNode *node) __asm__("FUN_08e65fc4");
CConstituentNode *getRoot(void *node) __asm__("FUN_08e5b098");
CConstituentNode *findNode(CConstituentNode *node, SNodePath *path, int create) __asm__("FUN_08e6e87c");
int isSameNode(CConstituentNode *first, const CConstituentNode *second) __asm__("FUN_08e666a4");
CPatType *getPatType(CFeatureNode *type) __asm__("FUN_08e5eeec");
void *getCastable(CPattern *pattern) __asm__("FUN_08e5ec64");
CConstituentSet *getConstituentSet(void *node) __asm__("FUN_08e66a48");
CFufNode *findPatternNode(const CPattern *pattern, const CConstituentNode *node, int isNumbered) __asm__("FUN_08e661a0");
const CConstituentNode *findNode(CConstituentSet *set, CFufNode *node) __asm__("FUN_08e6a34c");
int isPatternKnown(const CNamedPatterns *patterns, const CHBString *name, const CFeatureStringRef &text) __asm__("FUN_08e66780");

CPatType::CPatType(CPattern *pattern, const CPatternSpecRef &spec)
    : m_source(0), m_table(0), m_pattern(pattern), m_isOpen(spec->m_isOpen)
{
    isPatternEmpty = 0;
    unify(CPatternSource(new SPatternSource(createNodes(spec))), 0) == 1 ? (void)0 : (void)hbAssertFailed(371, sourceFilePatternType);
}

CPatType::CPatType(CPattern *pattern, CPatType *other)
    : m_source(0), m_matches(0), m_table(0), m_pattern(pattern), m_isOpen(other->m_isOpen)
{
    isPatternEmpty = 0;
    if (!other->isComplete())
        hbAssertFailed(446, sourceFilePatternType);
    if (!pattern)
        hbAssertFailed(447, sourceFilePatternType);
    CConstituentSet *set = getConstituentSet(getCastable(pattern));
    CPatternNodesRef nodes(new CPatternNodes(other->m_table.m_items.count()));
    for (int i = 0; i < other->m_table.m_items.count(); i++) {
        const CConstituentNode *copied = 0;
        const CConstituentNode *node = other->m_table.m_items[i]->getNode();
        if (node)
            copied = findNode(set, findPatternNode(other->m_pattern, node, 0));
        nodes->m_items.append(CPatternItemRef(other->m_table.m_items[i]->copy(copied)));
    }
    CPatternSource source(new SPatternSource(nodes));
    if (unify(source, 0) != 1)
        hbAssertFailed(460, sourceFilePatternType);
}

CPatType::CPatType(CPatType *other, const CPatternSpecRef &spec)
    : m_source(0), m_table(0), m_pattern(other ? other->m_pattern : 0),
      m_isOpen(other && (other->m_isOpen || spec->m_isOpen))
{
    isPatternEmpty = 0;
    if (!other) {
        hbAssertFailed(391, sourceFilePatternType);
        return;
    }
    if (!other->isComplete())
        hbAssertFailed(394, sourceFilePatternType);
    other->m_source->m_nodes.append(createNodes(spec));
    if (!unify(other->m_source, 1))
        isPatternEmpty = 1;
}

CPatType::CPatType(CPatType *other, const CPatTypeRef &second)
    : m_source(0), m_table(0), m_pattern(other ? other->m_pattern : 0),
      m_isOpen(other && (other->m_isOpen || second->m_isOpen))
{
    isPatternEmpty = 0;
    if (!other) {
        hbAssertFailed(412, sourceFilePatternType);
        return;
    }
    if (!other->isComplete() || !second->isComplete())
        hbAssertFailed(415, sourceFilePatternType);
    other->append(second);
    if (!unify(other->m_source, second->m_nodeAmount))
        isPatternEmpty = 1;
}

int CPatType::unify(const CPatternSource &source, int addedAmount)
{
    m_nodeAmount = source->m_nodes.count();
    m_addedAmount = addedAmount;
    m_source = source;
    m_matches = new SPatternMatch[m_nodeAmount];
    m_text.collect(source.get(), m_nodeAmount);
    for (int i = 0; i < m_nodeAmount; i++) {
        SPatternMatch &match = m_matches[i];
        match.m_nodes = source->m_nodes[i];
        match.m_position = 0;
    }
    return findNext();
}

CPatternNodesRef CPatType::createNodes(const CPatternSpecRef &spec)
{
    CPatternNodesRef nodes(new CPatternNodes(spec->m_items.count()));
    CConstituentSet *set = getConstituentSet(getCastable(m_pattern));
    if (!set)
        hbAssertFailed(598, sourceFilePatternType);
    for (int i = 0; i < spec->m_items.count(); i++) {
        CFufNode *node = getSpecNode(spec->m_items[i]);
        nodes->m_items.append(CPatternItemRef(new CPatternNodeItem(findSetNode(set, node))));
    }
    return nodes;
}

int CPatType::isKnown(const CNamedPatterns *patterns)
{
    if (patterns) {
        CFeatureString text;
        text.addReference();
        text.m_values.reserve(m_table.m_items.count());
        CFeatureValueRef value(0);
        for (int i = 0; i < m_table.m_items.count(); i++) {
            const CConstituentNode *node = m_table.m_items[i]->getNode();
            if (node) {
                value = new CFeatureValue(findPatternNode(m_pattern, node, 0));
                text.m_values.append(value);
            }
        }
        return isPatternKnown(patterns, patternSetName, CFeatureStringRef(&text));
    }
    hbAssertFailed(611, sourceFilePatternType);
    return 0;
}

int CPatType::isEqual(CFeatureNode *other) const
{
    CPatType *type = getPatType(other);
    if (!type)
        return 0;
    if (m_addedAmount || m_nodeAmount != m_source->m_nodes.count() || type->m_addedAmount
        || type->m_nodeAmount != type->m_source->m_nodes.count())
        hbAssertFailed(810, sourceFilePatternType);
    CConstituentNode *root = getRoot(getCastable(type->m_pattern));
    for (int i = 0; i < m_table.m_items.count(); i++) {
        m_table.m_items[i];
        type->m_table.m_items.at(i);
        CConstituentNode *node = findNode(root, getPath(m_table.m_items[i]->getNode()), 1);
        if (!node || !isSameNode(node, type->m_table.m_items.at(i)->getNode()))
            return 0;
    }
    return 1;
}

CFeatureRef CPatType::unifyType(const CFeatureRef &other)
{
    CHBTrace trace(&typeUnificationTrace);
    if (other->slot11())
        return CFeatureRef((CFeatureNode *)(CFufNode *)this);
    CPatType *type = getPatType(other.m_node);
    if (!type)
        return CFeatureRef(0);
    CFeatureRef unified((CFeatureNode *)(CFufNode *)new CPatType(this, CPatTypeRef(type)));
    if (isPatternEmpty)
        return CFeatureRef(0);
    return unified;
}

CFeatureRef CPatType::unifySpec(const CPatternSpecRef &spec)
{
    CHBTrace trace(&patternUnificationTrace);
    CFeatureRef unified((CFeatureNode *)(CFufNode *)new CPatType(this, spec));
    if (isPatternEmpty)
        return CFeatureRef(0);
    return unified;
}

CPatternSubset::CPatternSubset(const SPatternMatch *matches, int unused, int amount) : m_first(0), m_isReported(0)
{
    if (!matches)
        hbAssertFailed(331, sourceFilePatternType);
    for (int i = 0; i < amount; i++) {
        const SPatternMatch &match = matches[i];
        if (match.m_position != match.m_nodes->m_items.count() && match.m_nodes->m_items[match.m_position]->isRepeated())
            append(i);
    }
    m_amount = count();
    m_last = (1 << m_amount) - 1;
    if (m_amount && m_amount == amount)
        m_first++;
}
