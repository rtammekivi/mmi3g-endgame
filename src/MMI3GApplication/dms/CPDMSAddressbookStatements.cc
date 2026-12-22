/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN26CPDMSAddressbookStatementsC1Ev=0x085cb704 _ZTV26CPDMSAddressbookStatements=0x0958ab64 _ZN14CDMSScriptListC2Ev=0x08f5b190 _ZN14CHBVariantListC1Ei=0x085cb354 _ZN13CHBStringListC1Ei=0x0806c468 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN10CHBVariantC1Ei=0x08328d14 _ZN10CHBVariantC1ERK15CHBVariantTable=0x08328fd0 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN15CHBVariantTableD1Ev=0x08327d48 _ZN22CHBVariantTableBuilderC1Eii=0x08f5b114 _ZN22CHBVariantTableBuilderD1Ev=0x08f5afa4 */
#include "CPDMSAddressbookStatements.h"

enum { MAX_SIZE = 0x400000, PAGE_SIZE = 1024, CACHE_SIZE = 256 };

const char *const &processName() __asm__("FUN_0804d424");

extern const char sAddressbook[] __asm__("s_0958ab98");
extern const char sDatabaseMaxSize[] __asm__("s_0958aba4");
extern const char sAutoVacuum[] __asm__("s_0958abb8");
extern const char sSynchronousMode[] __asm__("s_0958abc4");
extern const char sPageSize[] __asm__("s_0958abd8");
extern const char sCacheSize[] __asm__("s_0958abe4");
extern const char sCreateDatabaseTarget[] __asm__("s_0958abf0");
extern const char sCreateTableCallLists[] __asm__("s_0958ac08");
extern const char sCreateTableVersion[] __asm__("s_0958ac20");
extern const char sCreateTableAddress[] __asm__("s_0958ac34");
extern const char sCreateTablePerson[] __asm__("s_0958ac48");
extern const char sCreateTablePhone[] __asm__("s_0958ac5c");
extern const char sCreateTablePin[] __asm__("s_0958ac70");
extern const char sCreateTableProfile[] __asm__("s_0958ac80");
extern const char sCreateTableProfileToDevice[] __asm__("s_0958ac94");
extern const char sCreateTableStorage[] __asm__("s_0958acb0");
extern const char sCreateTableOBEX[] __asm__("s_0958acc4");
extern const char sCreateTempTablesWindowOrder[] __asm__("s_0958acd8");

CPDMSAddressbookStatements::CPDMSAddressbookStatements()
    : m_parameters(16), m_statements(16), m_maxSize(MAX_SIZE), m_pageSize(PAGE_SIZE), m_cacheSize(CACHE_SIZE)
{
    CHBString process(processName());
    if (process == CHBString(sAddressbook)) {
        CHBVariantTableBuilder options(3, 1);
        {
            CHBString name(sDatabaseMaxSize);
            CHBVariant value(m_maxSize);
            options.add(name, value);
        }
        {
            CHBString name(sAutoVacuum);
            CHBVariant value(1);
            options.add(name, value);
        }
        {
            CHBString name(sSynchronousMode);
            CHBVariant value(3);
            options.add(name, value);
        }
        {
            CHBString name(sPageSize);
            CHBVariant value(m_pageSize);
            options.add(name, value);
        }
        {
            CHBString name(sCacheSize);
            CHBVariant value(m_cacheSize);
            options.add(name, value);
        }
        CHBVariant target(options.table());
        m_parameters.append(target);
        m_statements.append(CHBString(sCreateDatabaseTarget));
        CHBVariant none;
        m_parameters.append(none);
        m_statements.append(CHBString(sCreateTableCallLists));
        m_parameters.append(none);
        m_statements.append(CHBString(sCreateTableVersion));
        m_parameters.append(none);
        m_statements.append(CHBString(sCreateTableAddress));
        m_parameters.append(none);
        m_statements.append(CHBString(sCreateTablePerson));
        m_parameters.append(none);
        m_statements.append(CHBString(sCreateTablePhone));
        m_parameters.append(none);
        m_statements.append(CHBString(sCreateTablePin));
        m_parameters.append(none);
        m_statements.append(CHBString(sCreateTableProfile));
        m_parameters.append(none);
        m_statements.append(CHBString(sCreateTableProfileToDevice));
        m_parameters.append(none);
        m_statements.append(CHBString(sCreateTableStorage));
        m_parameters.append(none);
        m_statements.append(CHBString(sCreateTableOBEX));
        m_parameters.append(none);
        m_statements.append(CHBString(sCreateTempTablesWindowOrder));
    }
}
