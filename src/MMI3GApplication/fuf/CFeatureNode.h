#ifndef CFEATURENODE_H
#define CFEATURENODE_H

#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char emptyStringData[] __asm__("d_09a31390");

class CHBString {
public:
    CHBString() : m_data(emptyStringData) {}
    CHBString(const CHBString &other);
    ~CHBString();
    const char *text() const { return m_data + 17; }

private:
    const char *m_data;
};

class CTypeInfo;
class CFeatureNode;
class CConstituentNode;
struct CFeatureEntry;

struct CFeatureRef {
    CFeatureRef(CFeatureNode *node);
    CFeatureRef(const CFeatureRef &other);
    ~CFeatureRef();
    CFeatureRef &operator=(CFeatureNode *node) __asm__("FUN_08e62ff0");
    CFeatureNode *operator->() const { return m_node; }
    CFeatureNode *get() const { return m_node; }
    CFeatureNode &operator*() const { return *m_node; }

    CFeatureNode *m_node;
};

struct CFeatureResult {
    CFeatureResult(const CFeatureResult &other);
    ~CFeatureResult();

    CFeatureNode *m_node;
};

struct SNodeRange {
    int m_first;
    int m_last;
};

CFeatureResult makeResult(const CFeatureRef &other) __asm__("FUN_08e739fc");

class CFufObject {
public:
    virtual ~CFufObject();

private:
    int m_references;
};

class CFufCastable {
public:
    virtual ~CFufCastable();
    virtual void *castTo(const CTypeInfo *type);
};

class CFufNode : public CFufObject, public CFufCastable {
public:
    CFufNode();
    virtual ~CFufNode();
    virtual CHBString describe() const;
    virtual void *castTo(const CTypeInfo *type);
};

class CKeyNode : public CFufNode {
public:
    CKeyNode(const CHBString *key);
    virtual ~CKeyNode();

protected:
    const CHBString *m_key;
};

class CFeatureNode : public CKeyNode {
public:
    CFeatureNode(const CHBString *key);
    virtual ~CFeatureNode();
    virtual int slot4();
    virtual int slot5();
    virtual int slot6();
    virtual int slot7();
    virtual int slot8();
    virtual int slot9();
    virtual int slot10();
    virtual int slot11();
    virtual int slot12();
    virtual int slot13();
    virtual int slot14();
    virtual int isSame(CFeatureNode *other);
    virtual CFeatureRef unifyAt(const CFeatureRef &other, CFeatureEntry *entry, CFeatureEntry *otherEntry);
    virtual CFeatureRef unify(const CFeatureRef &other, CConstituentNode *left, CConstituentNode *right);
    virtual int slot18();
    virtual CFeatureRef combine(const CFeatureResult &other);
    const CHBString *getKey() const { return m_key; }
};

class CFufEnvironment {
public:
    static CFufEnvironment *instance() __asm__("FUN_08e72610");
    const CFeatureRef &getTopType() const __asm__("FUN_08e5b976");
    const CFeatureRef &getBasicType(int index) const __asm__("FUN_08e6f200");
    unsigned isMarkUsed(unsigned short mark) const { return m_marks.isUsed(mark); }

    int m_0[6];
    unsigned short m_mark;

    unsigned short getMark() const { return m_mark; }

    struct CNodeMarkSet {
        unsigned isUsed(unsigned short mark) const __asm__("FUN_08e7234c");

        int m_0[4];
    } m_marks;
};

extern CConstituentNode *unificationLeft __asm__("d_09a5b240");
extern CConstituentNode *unificationRight __asm__("d_09a5b244");
extern const CHBString *bottomTypeName __asm__("d_09d115d8");
extern const CHBString *anyTypeName __asm__("d_09d11594");

#endif
