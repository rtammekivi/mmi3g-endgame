/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 d_09a31390=0x09a31390 _ZN8CGQdbApiC1ERK9CHBString=0x08f94574 _ZN8CGQdbApiD1Ev=0x08f94788 */
#include "CQdbJob.h"

struct CConsoleCommand;
struct CConsoleArg;

extern CConsoleCommand setLocaleCommand __asm__("d_09cda1fc");
extern CConsoleArg setLocaleLocale __asm__("d_09cda1ec");
extern CConsoleArg setLocaleCountry __asm__("d_09cda1dc");
extern CConsoleArg setLocaleCollationLevel __asm__("d_09cda1cc");
extern CConsoleArg setLocaleReindex __asm__("d_09cda1bc");
extern CConsoleCommand dataSourceCommand __asm__("d_09cda184");
extern CConsoleArg dataSourceDatabase __asm__("d_09cda174");

extern const CHBTraceInfo databaseTrace __asm__("d_09cda270");
extern const CHBString deviceName __asm__("d_09cda154");
extern const CHBString noDataSource __asm__("d_09a6b4c0");
extern const char consoleOwner[] __asm__("d_09cda260");
extern const char sCannotConnect[] __asm__("s_094f9a8c");
extern const char sDataSource[] __asm__("s_094f9aa4");

void getArgInt(CConsoleCommand *cmd, CConsoleArg *arg, int *out) __asm__("FUN_0807c07c");
void getArgInt(CConsoleCommand *cmd, CConsoleArg *arg, unsigned *out) __asm__("FUN_0807c07c");
void getArgString(CConsoleCommand *cmd, CConsoleArg *arg, CHBString *out) __asm__("FUN_0807c09c");

class CSGMmeDBProxy {
public:
    int setLocale(const void *owner, const CHBString &locale, const CHBString &country, const int &collationLevel,
                  int reindex) __asm__("FUN_08456028");
};

CSGMmeDBProxy *lookupDatabaseProxy(const char *name) __asm__("FUN_08455f50");
void releaseDatabaseProxy(CSGMmeDBProxy *proxy) __asm__("FUN_08455f7c");

int setLocaleConsole() __asm__("FUN_083d7b08");
int dataSourceConsole() __asm__("FUN_083d7c18");

int setLocaleConsole()
{
    CHBString locale;
    CHBString country;
    int reindex;
    getArgInt(&setLocaleCommand, &setLocaleReindex, &reindex);
    getArgString(&setLocaleCommand, &setLocaleLocale, &locale);
    getArgString(&setLocaleCommand, &setLocaleCountry, &country);
    unsigned collationLevel;
    getArgInt(&setLocaleCommand, &setLocaleCollationLevel, &collationLevel);
    CSGMmeDBProxy *proxy = lookupDatabaseProxy(deviceName.c_str());
    if (proxy) {
        proxy->setLocale(consoleOwner, locale, country, collationLevel, reindex != 0);
        releaseDatabaseProxy(proxy);
    }
    return 0;
}

int dataSourceConsole()
{
    CHBTrace trace(&databaseTrace);
    CHBString database(0);
    getArgString(&dataSourceCommand, &dataSourceDatabase, &database);
    CGQdbApi qdb(database);
    if (qdb.connect(1)) {
        trace.error(sCannotConnect, qdb.path().c_str());
    } else {
        if (qdb.dataSource() != noDataSource)
            trace.info(sDataSource, database.c_str(), qdb.dataSource().c_str());
        qdb.disconnect();
    }
    return 0;
}
