#ifndef CPMMEDMSDATABASE_H
#define CPMMEDMSDATABASE_H

#pragma interface

#include "CHBString.h"

struct SCollatorData;

class CCollator {
public:
    virtual ~CCollator();
    virtual void collatorSlot2();
    virtual void collatorSlot3();
    virtual void collatorSlot4();
    virtual void collatorSlot5();
    virtual void collatorSlot6();
    virtual void collatorSlot7();
    virtual void collatorSlot8();
    virtual void collatorSlot9();
    virtual void collatorSlot10();
    virtual void setStrength(int strength);
};

class CDMSCollator : public CCollator {
public:
    CDMSCollator(const SCollatorData &data, const CHBString &language, const CHBString &country, int strength);
    virtual ~CDMSCollator();
    static void *operator new(unsigned size) throw();

private:
    int m_4[7];
};

class CDMSCollatorMap {
public:
    int insert(const CHBString &name, CCollator *const &collator) __asm__("FUN_083127e8");

private:
    int m_0[7];
};

class CDMSDatabase {
public:
    CDMSDatabase();
    virtual void databaseSlot0();
    virtual void databaseSlot1();
    virtual void databaseSlot2();
    virtual void databaseSlot3();
    virtual void databaseSlot4();
    virtual void databaseSlot5();
    virtual void databaseSlot6();
    virtual void databaseSlot7();
    virtual void databaseSlot8();
    virtual void databaseSlot9();
    virtual void databaseSlot10();
    virtual void databaseSlot11();
    virtual void databaseSlot12();
    virtual void databaseSlot13();
    virtual void databaseSlot14();
    virtual void databaseSlot15();
    virtual void databaseSlot16();

protected:
    CDMSCollatorMap m_collators;
};

class CDMSStatementFactory {
public:
    virtual void factorySlot0();
};

class CDMSTableList {
public:
    CDMSTableList();

private:
    int m_0[0x788];
};

class CDMSStatementList {
public:
    CDMSStatementList();

private:
    int m_0[10];
};

class CDMSStatements {
public:
    CDMSStatements();

private:
    int m_0;
};

class CPMMEDMSDatabase : public CDMSDatabase, public CDMSStatementFactory {
public:
    CPMMEDMSDatabase();
    virtual void databaseSlot0();
    virtual void factorySlot0();

private:
    CDMSTableList m_tables;
    CDMSStatementList m_statementList;
    CDMSStatements m_statements;
};

#endif
