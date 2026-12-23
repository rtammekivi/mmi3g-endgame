/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZN10CValueListC1Ei=0x08e6654c _ZN11CFeatureRefD1Ev=0x08e5a73c */
#include "CPatternType.h"

struct SNodeList {
    CConstituentNode *&operator[](int index) __asm__("FUN_08e5f1cc");
    int count() const { return m_count; }

private:
    int m_count;
};

int isSameFeature(const CConstituentNode *first, const CConstituentNode *second) __asm__("FUN_08e6cd8c");

class CGraphBuilder {
public:
    int isUniform(SNodeList &nodes) __asm__("FUN_08e6a5cc");
};

class CValueList {
public:
    CValueList(int size);
    void append(int const &value) __asm__("FUN_08e68164");

private:
    int m_0[4];
};

class CValueTable {
public:
    unsigned count() const __asm__("FUN_08c7c44a");
    int first() const __asm__("FUN_08c7c3fc");
    int next(int position) const __asm__("FUN_08c7c3a0");
    int &operator[](int position) __asm__("FUN_08e66e20");
    CValueList *getValues() __asm__("FUN_08e68180");
};

class CCurNode {
public:
    int isFree() __asm__("FUN_08e71080");
};

struct SCurNode {
    CCurNode *get() const __asm__("FUN_08e70fec");

    CCurNode *m_node;
};

SCurNode &getCurrentNode(CConstituentNode *node) __asm__("FUN_08e6e0a0");
CConstituentNode *&getChildNode(CConstituentNode *node, int index) __asm__("FUN_08e6e0b8");
int isChildFree(CConstituentNode *node, int index) __asm__("FUN_08e6e0d0");

int CGraphBuilder::isUniform(SNodeList &nodes)
{
    int isSame = 1;
    CConstituentNode *first = nodes[0];
    for (int i = 1; i < nodes.count() && isSame; i++)
        isSame = isSameFeature(first, nodes[i]) != 0;
    if (!isSame)
        return 0;
    return 1;
}

CValueList *CValueTable::getValues()
{
    if (count() <= 1)
        return 0;
    CValueList *values = new CValueList(count());
    for (int position = first(); position; position = next(position)) {
        int value = (*this)[position];
        values->append(value);
    }
    return values;
}

int isChildFree(CConstituentNode *node, int index)
{
    SCurNode current = getCurrentNode(node);
    CConstituentNode *child = getChildNode(node, index);
    int result = 0;
    CFeatureRef value = getFeatureEntry(child)->m_values.getValue();
    if (value.m_node && current.get()->isFree())
        result = 1;
    return result;
}
