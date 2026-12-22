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
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
};

class CPatternHead {
public:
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
    CCsetType *m_type;
};

struct CPathRef {
    CPathType *m_type;
};

class CSetValue;
class CPatternValue;
class CPattern;

class CCsetType : public CSetHead, public CTypeNode, public CSetBase {
public:
    CCsetType(const CSetValue &first, const CSetValue &second);
    CCsetType(const CSetRef &first, const CSetRef &second);
    CCsetType(const CSetRef &first, const CPathRef &second);
    virtual ~CCsetType();
    int merge(CSetBase *first, CSetBase *second) __asm__("FUN_08e6b430");

private:
    CSetElements m_elements;
    CPattern *m_pattern;
};

class CPatternCursor {
public:
    void clear() __asm__("FUN_08e66aac");
};

struct SPatternSource {
    int m_0[3];
    CPatternCursor m_cursor;
};

class CPatternSource {
public:
    ~CPatternSource();
    SPatternSource *operator->() const { return m_source; }

private:
    SPatternSource *m_source;
};

class CPatternTable {
public:
    ~CPatternTable();

private:
    int m_0[12];
};

class CPatternText {
public:
    ~CPatternText();

private:
    int m_0[20];
};

class CPatternRows {
public:
    ~CPatternRows();

private:
    int m_0[4];
};

class CPatternStates {
public:
    ~CPatternStates();

private:
    int m_0[6];
};

class CPatType : public CPatternHead, public CTypeNode {
public:
    CPatType(const CPatternValue &first, const CPatternValue &second);
    virtual ~CPatType();

private:
    int m_16;
    int m_amount;
    CPatternSource m_source;
    int *m_matches;
    CPatternTable m_table;
    CPatternText m_text;
    CPatternRows m_rows;
    CPatternStates m_states;
    CPattern *m_pattern;
    int m_204;
};

#endif
