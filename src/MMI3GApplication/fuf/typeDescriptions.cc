/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CTextListC1Eii=0x08e6af30 _ZN9CTextListD1Ev=0x086fb124 */
#include "CHBString.h"

extern const char textEmptyNodes[] __asm__("s_0986e6d0");
extern const char textNodesStart[] __asm__("s_0986e6d4");
extern const char textNodeSeparator[] __asm__("s_0986e6d8");
extern const char textNodesEnd[] __asm__("s_0986e6dc");
extern const char textEmptyItems[] __asm__("s_0986e324");
extern const char textItemsStart[] __asm__("s_0986e328");
extern const char textItemSeparator[] __asm__("s_0986e32c");
extern const char textItemsEnd[] __asm__("s_0986e330");
extern const char textNameSeparator[] __asm__("s_0986e800");
extern const char textLevelStart[] __asm__("s_0986e724");
extern const char textLevelMark[] __asm__("s_0986e728");
extern const char textLevelSeparator[] __asm__("s_0986e72c");
extern const char textLevelEnd[] __asm__("s_0986e730");
extern const char textPathStart[] __asm__("s_0986e734");
extern const char textPathEnd[] __asm__("s_0986e738");
extern const char textEmptySet[] __asm__("s_0986e834");
extern const char textSetStart[] __asm__("s_0986e838");
extern const char textSetEnd[] __asm__("s_0986e83c");
extern const char textNoValues[] __asm__("s_0986e84c");
extern const char textNoMembers[] __asm__("s_0986e284");
extern const char textMemberSeparator[] __asm__("s_0986e288");

class CPattern;
class CFDNode;

extern CPattern *currentPattern __asm__("d_09a5b228");
extern CPattern *describedPattern __asm__("d_09a5b22c");

class CTextList {
public:
    CTextList(int capacity, int step);
    ~CTextList();
    int append(const CHBString &text) __asm__("FUN_086fa6e8");
    const CHBString &operator[](int index) const __asm__("FUN_0806c590");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[5];
};

class CDescribed {
public:
    virtual ~CDescribed();
    virtual CHBString describe() const;
};

CHBString &appendNode(CHBString &text, const CDescribed *node) __asm__("FUN_08e625f0");
CHBString &appendLevel(CHBString &text, int level) __asm__("FUN_08e6211c");

class CDescribedList {
public:
    bool isEmpty() const { return m_count == 0; }
    int count() const { return m_count; }
    CDescribed *const &operator[](int index) const __asm__("FUN_08e6ae48");

private:
    int m_count;
    int m_4[3];
};

class CDescribedNodes {
public:
    CHBString describe() const __asm__("FUN_08e71a6c");

private:
    int m_0[3];
    CDescribedList m_nodes;
};

class CPatternItem {
public:
    virtual ~CPatternItem();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual CHBString describe(CPattern *pattern) const;
};

class CPatternItemList {
public:
    bool isEmpty() const { return m_count == 0; }
    int count() const { return m_count; }
    CPatternItem *const &operator[](int index) const __asm__("FUN_08e66be8");

private:
    int m_count;
    int m_4[3];
};

class CPatternNodes {
public:
    CHBString describe() const __asm__("FUN_08e6bd14");

private:
    int m_0[3];
    CPatternItemList m_items;
};

class CNameList {
public:
    CHBString describe() const __asm__("FUN_08e72830");
    const CHBString *const &operator[](int index) const __asm__("FUN_08e5e77c");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CFeaturePath {
public:
    CHBString describe() const __asm__("FUN_08e71d10");

private:
    int m_0[3];
    CNameList m_names;
    int m_depth;
};

class CSetContent {
public:
    virtual ~CSetContent();
    virtual void slot2();
    virtual int count() const;
    virtual CHBString describe() const;
};

class CSetHolder {
public:
    virtual ~CSetHolder();
    virtual const CSetContent *getContent() const;
    CHBString describe() const __asm__("FUN_08e728d8");
};

class CValueSet : public CSetContent {
public:
    CHBString describeValues() const __asm__("FUN_08e72a88");

private:
    CDescribedList m_values;
};

class CMemberList {
public:
    bool isEmpty() const { return m_count == 0; }
    CFDNode *const &operator[](int index) const __asm__("FUN_08e5f1cc");

    int m_count;
    int m_4[3];
};

CDescribed *getPath(CPattern *pattern, CFDNode *node, int isNumbered) __asm__("FUN_08e661a0");

class CNodeSet : public CSetContent {
public:
    CHBString describeMembers() const __asm__("FUN_08e6b9b0");

private:
    CMemberList m_members;
};

CHBString CDescribedNodes::describe() const
{
    if (m_nodes.isEmpty())
        return textEmptyNodes;
    CHBString text(textNodesStart);
    int last = m_nodes.count() - 1;
    for (int i = 0; i < last; i++)
        appendNode(text, m_nodes[i]).append(textNodeSeparator);
    return appendNode(text, m_nodes[last]).append(textNodesEnd);
}

CHBString CPatternNodes::describe() const
{
    if (m_items.isEmpty())
        return textEmptyItems;
    CHBString text(textItemsStart);
    int last = m_items.count() - 1;
    for (int i = 0; i < last; i++)
        text.append(m_items[i]->describe(describedPattern)).append(textItemSeparator);
    return text.append(m_items[last]->describe(describedPattern)).append(textItemsEnd);
}

CHBString CNameList::describe() const
{
    CHBString text;
    if (m_count == 0)
        return text;
    int last = m_count - 1;
    for (int i = 0; i < last; i++)
        text.append(*(*this)[i]).append(textNameSeparator);
    return text.append(*(*this)[last]);
}

CHBString CFeaturePath::describe() const
{
    if (m_depth == 0 && m_names.count() == 1)
        return *m_names[0];
    CHBString text;
    if (m_depth != 0) {
        text.append(textLevelStart);
        if (m_depth > 0) {
            text.append(textLevelMark);
            if (m_depth > 1)
                appendLevel(text, m_depth);
            if (m_names.count() != 0)
                text.append(textLevelSeparator);
        }
        text.append(m_names.describe()).append(textLevelEnd);
    } else if (m_names.count() != 0) {
        text.append(textPathStart).append(m_names.describe()).append(textPathEnd);
    }
    return text;
}

CHBString CSetHolder::describe() const
{
    if (!getContent()->count())
        return textEmptySet;
    CHBString text;
    return text.append(textSetStart).append(getContent()->describe()).append(textSetEnd);
}

CHBString CValueSet::describeValues() const
{
    if (m_values.count() == 0)
        return textNoValues;
    CHBString text;
    CTextList texts(1, count());
    for (int i = 0; i < count(); i++)
        texts.append(m_values[i]->describe());
    return text.append(texts[texts.count() - 1]).append(textSetEnd);
}

CHBString CNodeSet::describeMembers() const
{
    if (m_members.m_count == 0)
        return textNoMembers;
    CHBString text;
    CTextList texts(1, count());
    for (int i = 0; i < count(); i++)
        texts.append(getPath(currentPattern, m_members[i], 1)->describe());
    int last = count();
    while (--last)
        text.append(texts[last]).append(textMemberSeparator);
    return text.append(texts[0]);
}
