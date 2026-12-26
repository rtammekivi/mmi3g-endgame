#ifndef CUNIFIABLETYPES_H
#define CUNIFIABLETYPES_H

#pragma interface

#include "CPatternType.h"

void operator delete[](void *p);

class CTypeNode : public CFufNode {
public:
    CTypeNode();
    virtual ~CTypeNode();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
};

class CSetHead {
public:
    CSetHead();
    virtual ~CSetHead();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual const CHBString &getKind() const;
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual CHBString describeSet() const;
    virtual void slot10();
};

class CPatternHead {
public:
    CPatternHead();
    virtual ~CPatternHead();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
};

class CSetBase {
public:
    virtual ~CSetBase();
};

class CPathType : public CPatternHead, public CFufObject, public CSetBase {
};

class CSetElements {
public:
    CSetElements(int amount);

private:
    int m_0[5];
};

class CCsetType;

struct CSetRef {
    CSetRef(CCsetType *type);
    ~CSetRef();

    CCsetType *m_type;
};

struct CPathRef {
    CPathType *m_type;
};

class CSetValue;
class CPattern;

class CCsetType : public CSetHead, public CTypeNode, public CSetBase {
public:
    CCsetType(const CSetValue &first, const CSetValue &second);
    CCsetType(const CSetRef &first, const CSetRef &second);
    CCsetType(const CSetRef &first, const CPathRef &second);
    virtual ~CCsetType();
    CFeatureRef unifyType(const CFeatureRef &other) __asm__("FUN_08e6b584");
    CFeatureRef unifySpec(const CPathRef &spec) __asm__("FUN_08e6b79c");
    int merge(CSetBase *first, CSetBase *second) __asm__("FUN_08e6b430");

private:
    CSetElements m_elements;
    CPattern *m_pattern;
};

class CPatternItem {
public:
    virtual ~CPatternItem();
    virtual int isRepeated() const;
    virtual void slot3();
    virtual const CConstituentNode *getNode() const;
    virtual CPatternItem *copy(const CConstituentNode *node) const;
};

class CPatternItemRef {
public:
    CPatternItemRef(CPatternItem *item);
    ~CPatternItemRef();
    CPatternItem *operator->() const { return m_item; }

private:
    CPatternItem *m_item;
};

class CPatternItemList {
public:
    int count() const { return m_count; }
    const CPatternItemRef &operator[](int index) const __asm__("FUN_08e66be8");
    const CPatternItemRef &at(int index) const __asm__("FUN_08e665a0");
    void append(const CPatternItemRef &item) __asm__("FUN_08e687a8");
    void clear() __asm__("FUN_08e68a14");
    void removeLast() __asm__("FUN_08e66b6a");

private:
    int m_count;
    int m_4[3];
};

class CPatternNodes {
public:
    CPatternNodes(int capacity);

    int m_0[3];
    CPatternItemList m_items;
};

class CPatternNodesRef {
public:
    CPatternNodesRef(CPatternNodes *nodes);
    ~CPatternNodesRef();
    CPatternNodes *operator->() const { return m_nodes; }

private:
    CPatternNodes *m_nodes;
};

class CPatternNodesList {
public:
    int count() const { return m_count; }
    CPatternNodes *&operator[](int index) __asm__("FUN_08e66d7c");
    void append(const CPatternNodesRef &nodes) __asm__("FUN_08e684fc");
    void removeLast() __asm__("FUN_08e66aac");

private:
    int m_count;
    int m_4[3];
};

struct SPatternSource {
    SPatternSource(const CPatternNodesRef &nodes);

    int m_0[3];
    CPatternNodesList m_nodes;
};

class CPatternSource {
public:
    CPatternSource(SPatternSource *source);
    ~CPatternSource();
    CPatternSource &operator=(SPatternSource *source) __asm__("FUN_08e676e0");
    CPatternSource &operator=(const CPatternSource &other) { return *this = other.m_source; }
    SPatternSource *operator->() const { return m_source; }
    SPatternSource *get() const { return m_source; }

private:
    SPatternSource *m_source;
};

struct SPatternMatch {
    SPatternMatch() : m_nodes(0), m_position(0) {}
    SPatternMatch(CPatternNodes *nodes, int position) : m_nodes(nodes), m_position(position) {}

    CPatternNodes *m_nodes;
    int m_position;
};

class CPatternSpecItems {
public:
    int count() const { return m_count; }
    CFufNode *&operator[](int index) __asm__("FUN_08e66d48");

private:
    int m_count;
    int m_4[3];
};

struct SPatternSpec {
    int m_0[3];
    CPatternSpecItems m_items;
    int m_isOpen;
};

class CPatternSpecRef {
public:
    ~CPatternSpecRef();
    SPatternSpec *operator->() const { return m_spec; }

private:
    SPatternSpec *m_spec;
};

class CPatternTable {
public:
    CPatternTable(void *owner);
    ~CPatternTable();
    void append(const CPatternItemRef &item) __asm__("FUN_08e77f5c");
    void append(const CPatternItemRef &item, int isRepeated) __asm__("FUN_08e77f1c");
    CPatternItemList &items() { return m_items; }

    int m_0[3];
    CPatternItemList m_items;

private:
    int m_28[5];
};

class CFeatureIndexTable;
class CPatternSubset;
class CPatternState;

class CPatternText {
public:
    CPatternText();
    ~CPatternText();
    void collect(SPatternSource *source, int amount) __asm__("FUN_08e67354");
    void clear() __asm__("FUN_08e67420");
    int subtract(const CFeatureIndexTable &features) __asm__("FUN_08e675f4");
    void add(const CFeatureIndexTable &features) __asm__("FUN_08e675c0");

private:
    int m_0[20];
};

class CPatternRows {
public:
    CPatternRows();
    ~CPatternRows();
    void clear() __asm__("FUN_08e677cc");
    int count() const { return m_count; }
    void append(CPatternSubset *const &row) __asm__("FUN_08e68ba0");
    CPatternSubset *&getLast() __asm__("FUN_08e67754");
    void removeLast() __asm__("FUN_08e67788");

private:
    int m_count;
    int m_4[3];
};

class CPatternStates {
public:
    CPatternStates();
    ~CPatternStates();
    void clear() __asm__("FUN_08e678f4");
    void append(CPatternState *const &state) __asm__("FUN_08e68d0c");
    CPatternState *&getLast() __asm__("FUN_08e67898");
    void removeLast() __asm__("FUN_08e678b0");

private:
    int m_0[4];

public:
    CPatternSubset *m_row;
    CPatternState *m_state;
};

class CPatTypeRef;

class CPatType : public CPatternHead, public CTypeNode {
public:
    CPatType(CPattern *pattern, const CPatternSpecRef &spec);
    CPatType(CPattern *pattern, CPatType *other);
    CPatType(CPatType *other, const CPatternSpecRef &spec);
    CPatType(CPatType *other, const CPatTypeRef &second);
    virtual ~CPatType();
    CFeatureRef unifySpec(const CPatternSpecRef &spec) __asm__("FUN_08e69908");
    CFeatureRef unifyType(const CFeatureRef &other) __asm__("FUN_08e696a0");
    void rebuild() __asm__("FUN_08e691a8");
    int isEqual(CFeatureNode *other) const __asm__("FUN_08e66c28");
    int isKnown(const class CNamedPatterns *patterns) __asm__("FUN_08e67d08");

private:
    bool isComplete() const __asm__("FUN_08e66704");
    bool isComplete(int *isEmpty) const __asm__("FUN_08e66b2c");
    int unify(const CPatternSource &source, int addedAmount) __asm__("FUN_08e690f4");
    int findNext() __asm__("FUN_08e68d28");
    void append(const CPatTypeRef &other) __asm__("FUN_08e68518");
    CPatternNodesRef createNodes(const CPatternSpecRef &spec) __asm__("FUN_08e687c4");

    int m_nodeAmount;
    int m_addedAmount;
    CPatternSource m_source;
    SPatternMatch *m_matches;
    CPatternTable m_table;
    CPatternText m_text;
    CPatternRows m_rows;
    CPatternStates m_states;
    CPattern *m_pattern;
    int m_isOpen;
};

class CPatTypeRef {
public:
    CPatTypeRef(CPatType *type);
    ~CPatTypeRef();
    CPatType *operator->() const { return m_type; }

private:
    CPatType *m_type;
};

#endif
