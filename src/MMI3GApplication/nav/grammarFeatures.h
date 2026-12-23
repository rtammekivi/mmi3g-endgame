#ifndef GRAMMARFEATURES_H
#define GRAMMARFEATURES_H

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CGrammarSymbol;
class CFeature;
class CFeatureNode;

class CFeatureNodeRef {
public:
    CFeatureNodeRef(CFeatureNode *node);
    CFeatureNodeRef(const CFeatureNodeRef &other);
    ~CFeatureNodeRef();
    CFeatureNode *operator->() const { return m_node; }
    CFeatureNode *get() const { return m_node; }

private:
    CFeatureNode *m_node;
};

class CFeatureNode {
public:
    virtual ~CFeatureNode();
    virtual int handle2();
    virtual int count();
    virtual int isComplex();
    virtual int handle5();
    virtual int isTyped();
    virtual int handle7();
    virtual CFeatureNode *features();
    virtual int handle9();
    virtual int handle10();
    virtual int handle11();
    virtual int isEmpty();
    virtual int handle13();
    virtual int handle14();
    virtual int handle15();
    virtual CFeatureNodeRef unify(const CFeatureNodeRef &other, int from, int to);
};

class CFeatureCell {
public:
    CFeatureNodeRef get() const __asm__("FUN_08e6d474");
    void set(int state) __asm__("FUN_08e6da08");
    int id() const __asm__("FUN_08e6d398");

    int m_0[6];
    int m_references;
};

class CFeature {
public:
    CFeature *resolve() __asm__("FUN_08e6dde4");
    CFeature *find(CGrammarSymbol *name, int options) __asm__("FUN_08e5b1a8");
    CFeatureNodeRef type() const __asm__("FUN_08e6cbac");
    void release() __asm__("FUN_08e6e21c");
    int depth() __asm__("FUN_08e65fc4");
    int rank() __asm__("FUN_08e5ec74");
    CFeatureCell *cell() { return &resolve()->m_cell; }
    CFeatureNodeRef value() { return resolve()->m_cell.get(); }

    int m_0[3];
    CGrammarSymbol *m_name;
    int m_16[23];
    CFeatureCell m_cell;
};

class CFeatureListIterator {
public:
    int isAtEnd() const __asm__("FUN_08e5b268");
    CFeatureNode *current() const __asm__("FUN_08e5b29c");
    void next() __asm__("FUN_08e5b24c");

private:
    struct SList {
        int m_0[3];
        int m_count;
    };

    SList *m_list;
    int m_index;
    int m_8;
};

#endif
