#ifndef CPDMSDATABASE_H
#define CPDMSDATABASE_H

#pragma interface

#include "CPAddressbookQueryCatalog.h"
#include "CPDMSAddressbookStatements.h"
#include "CPMMEDMSDatabase.h"

class CPDMSCollators {
public:
    CPDMSCollators();
    int insert(const CHBString &name, CCollator *const &collator) __asm__("FUN_083127e8");

private:
    int m_0[7];
};

class CPDMSExportStatements {
public:
    CPDMSExportStatements();

private:
    int m_0[9];
};

class CPDMSUnicodeCollator : public CCollator {
public:
    CPDMSUnicodeCollator();

private:
    int m_4[7];
};

class CPDMSJapanCollator : public CCollator {
public:
    CPDMSJapanCollator();

private:
    int m_4[14];
};

class CPDMSStatements {
public:
    CPDMSStatements();

private:
    int m_0;
};

class CPDMSDatabase : public CDMSDatabase, public CDMSStatementFactory {
public:
    CPDMSDatabase();
    virtual void databaseSlot0();
    virtual void factorySlot0();

private:
    CPDMSCollators m_collators;
    CPAddressbookQueryCatalog m_queries;
    CPDMSExportStatements m_exportStatements;
    CPDMSAddressbookStatements m_addressbookStatements;
    CPDMSUnicodeCollator m_unicodeCollator;
    CPDMSJapanCollator m_japanCollator;
    CPDMSStatements m_statements;
};

#endif
