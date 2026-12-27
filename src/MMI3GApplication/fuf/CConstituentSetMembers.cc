/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZN14CNodeMarkTableC1Ei=0x08e6d20c _ZN14CNodeMarkTableD1Ev=0x08e65794 _ZN16CFeatureValueRefC1EP13CFeatureValue=0x08e5b9fc _ZN16CFeatureValueRefD1Ev=0x08e5ba18 _ZN13CFeatureValueC1EPv=0x08e71c4c */
#include "CPatternType.h"

extern const char sourceFileConstituentSet[] __asm__("s_0986e258");
extern const CTypeInfo nodeSetType __asm__("d_09d114f4");

class CPattern;
class CExtFD;

struct SNodePath {
    int m_0;
};

struct SFeaturePathHead {
    int m_0[3];
};

struct SFeaturePath : public SFeaturePathHead, public SNodePath {
};

extern CPattern *currentPattern __asm__("d_09a5b228");

class CFeatureValue {
public:
    CFeatureValue(void *node);

private:
    int m_0[8];
};

class CFeatureValueRef {
public:
    CFeatureValueRef(CFeatureValue *value);
    ~CFeatureValueRef();

private:
    CFeatureValue *m_value;
};

class CNodeMarkTable {
public:
    CNodeMarkTable(int size);
    ~CNodeMarkTable();
    int &operator[](const CHBString *name) __asm__("FUN_08e6d248");
    int size() const { return m_size; }

private:
    int m_size;
    int m_4[3];
};

class CSetNodes {
public:
    CConstituentNode *&operator[](int index) __asm__("FUN_08e5f1cc");
    void reserve(int amount) __asm__("FUN_08e664dc");
    void append(CConstituentNode *const &node) __asm__("FUN_08e68164");

private:
    int m_0[4];
};

class CSetValues {
public:
    void reserve(int amount) __asm__("FUN_08e67c3c");
    void append(const CFeatureValueRef &value) __asm__("FUN_08e5c944");

private:
    int m_0[4];
};

class CSetPaths {
public:
    SFeaturePath *&operator[](int index) __asm__("FUN_08e6ae48");

private:
    int m_0[4];
};

class CSetContent {
public:
    virtual ~CSetContent();
    virtual void *castTo(const CTypeInfo *type);
    virtual int count();
};

class CNodeSet : public CSetContent {
public:
    int size() __asm__("FUN_08e6aad4");

    CSetNodes m_nodes;
};

class CValueSet : public CSetContent {
public:
    CSetValues m_values;
};

class CPathSet : public CSetContent {
public:
    CSetPaths m_paths;
};

class CSetHolder {
public:
    virtual ~CSetHolder();
    virtual CSetContent *getContent();
};

CPathSet *getPathSet(CSetContent *content) __asm__("FUN_08e6abbc");
void *getCastable(CPattern *pattern) __asm__("FUN_08e5ec64");
CExtFD *getDescription(void *node) __asm__("FUN_08e66a48");
int getFeatureCount(void *node) __asm__("FUN_08e5d9a8");
SFeaturePath *getPath(CConstituentNode *node) __asm__("FUN_08e65fc4");
SFeaturePath *getPath(CPattern *pattern, CConstituentNode *node, int isNumbered) __asm__("FUN_08e661a0");
CConstituentNode *findNode(CConstituentNode *node, SNodePath *path, int create) __asm__("FUN_08e6e87c");
CConstituentNode *findNode(CExtFD *description, SFeaturePath *path) __asm__("FUN_08e6a34c");
CConstituentNode *findPathNode(CExtFD *description, SFeaturePath *path) __asm__("FUN_08e6a414");
int isSameNode(CConstituentNode *first, CConstituentNode *second) __asm__("FUN_08e666a4");
const CHBString *getFeature(const CConstituentNode *node) __asm__("FUN_08e65510");

class CConstituentSet {
public:
    int isEqual(CNodeSet *first, CNodeSet *second, CConstituentNode *root) __asm__("FUN_08e6ad14");
    CConstituentNode *getMember(CSetContent *content, int index) __asm__("FUN_08e6ae7c");
    void addNodes(CNodeSet *target, CNodeSet *source) __asm__("FUN_08e6af58");
    void addPaths(CNodeSet *target, CSetContent *source) __asm__("FUN_08e6b0f4");
    int merge(CSetContent *first, CSetContent *second, CNodeMarkTable &marks) __asm__("FUN_08e6b2fc");
    int merge(CSetHolder *first, CSetHolder *second) __asm__("FUN_08e6b430");
    void addValues(CValueSet *target, CNodeSet *source) __asm__("FUN_08e6b864");

private:
    int m_0[5];
    CNodeSet m_members;
    CPattern *m_pattern;
};

int CConstituentSet::isEqual(CNodeSet *first, CNodeSet *second, CConstituentNode *root)
{
    if (!root)
        hbAssertFailed(479, sourceFileConstituentSet);
    if (first->count() != second->count())
        return 0;
    for (int i = 0; i < first->count(); i++) {
        CConstituentNode *node = findNode(root, getPath(first->m_nodes[i]), 1);
        if (!node || !isSameNode(node, second->m_nodes[i]))
            return 0;
    }
    return 1;
}

void CConstituentSet::addNodes(CNodeSet *target, CNodeSet *source)
{
    target->m_nodes.reserve(source->count());
    CExtFD *description = getDescription(getCastable(m_pattern));
    if (!description)
        hbAssertFailed(405, sourceFileConstituentSet);
    for (int i = 0; i < source->count(); i++) {
        CConstituentNode *node = findNode(description, getPath(currentPattern, source->m_nodes[i], 0));
        target->m_nodes.append(node);
    }
}

void CConstituentSet::addPaths(CNodeSet *target, CSetContent *source)
{
    CPathSet *paths = getPathSet(source);
    CNodeMarkTable marks(getFeatureCount(getCastable(m_pattern)));
    CExtFD *description = getDescription(getCastable(m_pattern));
    if (!description)
        hbAssertFailed(367, sourceFileConstituentSet);
    for (int i = 0; i < paths->count(); i++) {
        CConstituentNode *node = findPathNode(description, paths->m_paths[i]);
        const CHBString *name = getFeature(node);
        if (!marks[name]) {
            marks[name] = 1;
            target->m_nodes.append(node);
        }
    }
}

int CConstituentSet::merge(CSetContent *first, CSetContent *second, CNodeMarkTable &marks)
{
    CConstituentNode *node;
    int i;
    for (i = 0; i < first->count(); i++) {
        node = getMember(first, i);
        const CHBString *name = getFeature(node);
        if (!marks[name]) {
            marks[name] = 1;
            m_members.m_nodes.append(node);
        }
    }
    if (!second->count())
        return 1;
    int amount = 0;
    CNodeMarkTable secondMarks(marks.size());
    for (i = 0; i < second->count(); i++) {
        node = getMember(second, i);
        const CHBString *name = getFeature(node);
        if (!secondMarks[name]) {
            secondMarks[name] = 1;
            if (marks[name] && amount < m_members.size())
                amount++;
            else
                return 0;
        }
    }
    return amount == m_members.size();
}

int CConstituentSet::merge(CSetHolder *first, CSetHolder *second)
{
    CNodeMarkTable marks(getFeatureCount(getCastable(m_pattern)));
    CSetContent *firstContent = first->getContent();
    CSetContent *secondContent = second->getContent();
    int isMerged = 1;
    if (firstContent->count())
        isMerged = merge(firstContent, secondContent, marks);
    else if (secondContent->count())
        isMerged = merge(secondContent, firstContent, marks);
    return isMerged;
}

void CConstituentSet::addValues(CValueSet *target, CNodeSet *source)
{
    target->m_values.reserve(source->count());
    for (int i = 0; i < source->count(); i++) {
        CConstituentNode *node = source->m_nodes[i];
        SFeaturePath *path = getPath(m_pattern, node, 0);
        target->m_values.append(new CFeatureValue(path));
    }
}

CConstituentNode *CConstituentSet::getMember(CSetContent *content, int index)
{
    CNodeSet *nodes = content ? (CNodeSet *)content->castTo(&nodeSetType) : 0;
    CExtFD *description = getDescription(getCastable(m_pattern));
    CConstituentNode *member = 0;
    if (nodes) {
        member = nodes->m_nodes[index];
    } else {
        CPathSet *paths = getPathSet(content);
        if (paths)
            member = findPathNode(description, paths->m_paths[index]);
    }
    if (!member)
        hbAssertFailed(249, sourceFileConstituentSet);
    return member;
}
