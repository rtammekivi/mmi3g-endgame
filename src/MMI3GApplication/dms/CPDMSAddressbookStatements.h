#ifndef CPDMSADDRESSBOOKSTATEMENTS_H
#define CPDMSADDRESSBOOKSTATEMENTS_H

#pragma interface

#include "CHBString.h"

class CHBVariantTable {
public:
    ~CHBVariantTable();

private:
    int m_0[2];
};

class CHBVariant {
public:
    CHBVariant();
    CHBVariant(int value);
    CHBVariant(const CHBVariantTable &table);
    ~CHBVariant();

private:
    int m_0[2];
};

class CHBVariantTableBuilder {
public:
    CHBVariantTableBuilder(int columns, int rows);
    ~CHBVariantTableBuilder();
    void add(const CHBString &name, const CHBVariant &value) __asm__("FUN_08f5b088");
    CHBVariantTable table() __asm__("FUN_08f5af2c");

private:
    int m_0[4];
};

class CHBVariantList {
public:
    CHBVariantList(int capacity);
    void append(const CHBVariant &value) __asm__("FUN_085cb6e8");

private:
    int m_0[5];
};

class CHBStringList {
public:
    CHBStringList(int capacity);
    void append(const CHBString &value) __asm__("FUN_08064d54");

private:
    int m_0[4];
};

class CDMSScriptList {
public:
    CDMSScriptList();
    virtual void scriptListSlot0();
};

class CPDMSAddressbookStatements : public CDMSScriptList {
public:
    CPDMSAddressbookStatements();
    virtual void scriptListSlot0();

private:
    CHBVariantList m_parameters;
    CHBStringList m_statements;
    int m_maxSize;
    int m_pageSize;
    int m_cacheSize;
};

#endif
