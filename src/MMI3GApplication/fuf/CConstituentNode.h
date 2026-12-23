#ifndef CCONSTITUENTNODE_H
#define CCONSTITUENTNODE_H

#pragma interface

#include "CHBList.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CFeatureNode;
class CPattern;

class CFeatureTypeRef {
public:
    CFeatureTypeRef(CFeatureNode *type);
    CFeatureTypeRef(const CFeatureTypeRef &other);
    ~CFeatureTypeRef();
    CFeatureTypeRef &operator=(CFeatureNode *type) __asm__("FUN_08e62ff0");
    CFeatureTypeRef &operator=(const CFeatureTypeRef &other) { return *this = other.m_type; }
    CFeatureNode *operator->() const { return m_type; }
    CFeatureNode *get() const { return m_type; }

private:
    CFeatureNode *m_type;
};

class CFufEnvironment {
public:
    static CFufEnvironment *instance() __asm__("FUN_08e72610");
    CFeatureNode *getTopType() const __asm__("FUN_08e5b976");
    int getNextNumber() { return m_nodeAmount++; }
    int getNodeAmount() const { return m_nodeAmount; }

    char m_0[100];
    int m_nodeAmount;
};

class CFufReferenceCounter {
public:
    void addReference() { m_references++; }
    void release() __asm__("FUN_08e5a5f4");

private:
    int m_0;
    int m_references;
};

class CPatternBase {
private:
    int m_0;
};

class CPattern : public CPatternBase, public CFufReferenceCounter {
public:
    bool findNext() __asm__("FUN_08e68d28");
};

class CPatternRef {
public:
    CPatternRef(CPattern *pattern);
    CPatternRef(const CPatternRef &other) : m_pattern(other.m_pattern)
    {
        if (m_pattern)
            m_pattern->addReference();
    }
    CPatternRef &operator=(CPattern *pattern) __asm__("FUN_08e61364");
    CPatternRef &operator=(const CPatternRef &other) { return *this = other.m_pattern; }
    CPattern *get() const { return m_pattern; }

private:
    CPattern *m_pattern;
};

class CConstituentLevel {
public:
    CConstituentLevel(const int &first, const int &last);
    ~CConstituentLevel();

    int m_first;
    int m_last;
};

class CFufObject {
public:
    CFufObject();
    virtual ~CFufObject();
};

class CConstituentNode : public CFufObject {
public:
    CConstituentNode(CConstituentNode *root, CConstituentNode *parent, int index, int level,
                     CFufEnvironment *environment);
    virtual ~CConstituentNode();
    virtual CHBString describe() const = 0;
    virtual CConstituentNode *next();
    virtual CConstituentNode *getNextSibling();
    virtual CConstituentNode *getFirst() __asm__("FUN_08e61478");
    virtual CFeatureNode *getType();
    virtual CConstituentNode *slot7();
    virtual CHBString getText() const;
    virtual void slot9();
    virtual void slot10();
    virtual CHBString getLevelText() const;
    virtual void slot12();
    virtual void adopt(CConstituentNode *node);
    CHBString toString() const __asm__("FUN_08e61c7c");
    int getChildAmount() const __asm__("FUN_08e620a6");
    int isUnnumbered() const __asm__("FUN_08e620b6");
    CHBString describeLevel(bool isShort) const __asm__("FUN_08e621ac");
    void attach(CConstituentNode *root, CConstituentNode *parent, CConstituentNode *next, int level) __asm__("FUN_08e62190");
    void setLevel(int level) __asm__("FUN_08e61f0c");

    CConstituentNode *m_root;
    CConstituentNode *m_parent;
    int m_index;
    CConstituentLevel m_level;
    int m_position;
    int m_number;
    int m_32;
    CHBList<CConstituentNode *> m_children;
    CFufEnvironment *m_environment;
};

class CPatternCommand {
public:
    virtual ~CPatternCommand();
};

class CBranchNode : public CConstituentNode {
public:
    CBranchNode(CFufEnvironment *environment);
    virtual ~CBranchNode();
    virtual CHBString describe() const;
    CConstituentNode *addChild(CConstituentNode *child) __asm__("FUN_08e62ae0");

    CHBList<CPatternCommand *> m_commands;
    CFeatureTypeRef m_type;
};

struct SPatternPosition {
    SPatternPosition();

    CPatternRef m_pattern;
    int m_position;
};

class CPatBranchNode : public CBranchNode {
public:
    CPatBranchNode(CFufEnvironment *environment);
    virtual ~CPatBranchNode();
    virtual CConstituentNode *next() __asm__("FUN_08e61638");
    void restore() __asm__("FUN_08e615d4");
    void reset() __asm__("FUN_08e613a8");

    CHBList<SPatternPosition> m_positions;
    CPatternRef m_pattern;
};

#endif
