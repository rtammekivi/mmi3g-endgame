/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct sqlite3;
struct sqlite3_context;
struct sqlite3_value;
typedef void (*ScalarFunction)(sqlite3_context *context, int count, sqlite3_value **values);
typedef void (*FinalFunction)(sqlite3_context *context);

enum { SQLITE_UTF8 = 1 };

int createFunction(sqlite3 *database, const char *name, int count, int encoding, void *data, ScalarFunction function,
                   ScalarFunction step, FinalFunction final) __asm__("FUN_08049980");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void kanjiToPinYin(sqlite3_context *context, int count, sqlite3_value **values) __asm__("FUN_085ca864");
void kanjiToPinYinNoTP(sqlite3_context *context, int count, sqlite3_value **values) __asm__("FUN_085ca824");
void kanjiToSimplified(sqlite3_context *context, int count, sqlite3_value **values) __asm__("FUN_085ca7e4");
void nameConcat(sqlite3_context *context, int count, sqlite3_value **values) __asm__("FUN_085caa14");
void normNumber(sqlite3_context *context, int count, sqlite3_value **values) __asm__("FUN_085cabf0");
void normNumberCS(sqlite3_context *context, int count, sqlite3_value **values) __asm__("FUN_085cacf8");
void rowCount(sqlite3_context *context, int count, sqlite3_value **values) __asm__("FUN_085cad4c");
void lastStep(sqlite3_context *context, int count, sqlite3_value **values) __asm__("FUN_085cadb8");
void lastFinal(sqlite3_context *context) __asm__("FUN_085caf7c");

class CPDMSUserDefinedFunctions {
public:
    void registerFunctions(sqlite3 *database) __asm__("FUN_085caff8");
};

extern const CHBTraceInfo traceRegisterFunctions __asm__("d_09ce16d0");
extern const char sFile[] __asm__("s_0958a984");
extern const char sKanjiToPinYin[] __asm__("s_0958a9a4");
extern const char sKanjiToPinYinFailed[] __asm__("s_0958a9b4");
extern const char sKanjiToPinYinNoTP[] __asm__("s_0958a9ec");
extern const char sKanjiToSimplified[] __asm__("s_0958aa00");
extern const char sNameConcat[] __asm__("s_0958aa14");
extern const char sNameConcatFailed[] __asm__("s_0958aa20");
extern const char sNormNumber[] __asm__("s_0958aa58");
extern const char sNormNumberFailed[] __asm__("s_0958aa64");
extern const char sNormNumberCS[] __asm__("s_0958aa9c");
extern const char sRowCount[] __asm__("s_0958aaac");
extern const char sRowCountFailed[] __asm__("s_0958aab8");
extern const char sLast[] __asm__("s_0958aaec");
extern const char sLastFailed[] __asm__("s_0958aaf4");

void CPDMSUserDefinedFunctions::registerFunctions(sqlite3 *database)
{
    CHBTrace trace(&traceRegisterFunctions);
    if (database == 0)
        hbAssertFailed(595, sFile);
    if (createFunction(database, sKanjiToPinYin, 1, SQLITE_UTF8, 0, kanjiToPinYin, 0, 0) != 0)
        trace.error(sKanjiToPinYinFailed);
    if (createFunction(database, sKanjiToPinYinNoTP, 1, SQLITE_UTF8, 0, kanjiToPinYinNoTP, 0, 0) != 0)
        trace.error(sKanjiToPinYinFailed);
    if (createFunction(database, sKanjiToSimplified, 1, SQLITE_UTF8, 0, kanjiToSimplified, 0, 0) != 0)
        trace.error(sKanjiToPinYinFailed);
    if (createFunction(database, sNameConcat, 2, SQLITE_UTF8, 0, nameConcat, 0, 0) != 0)
        trace.error(sNameConcatFailed);
    if (createFunction(database, sNormNumber, -1, SQLITE_UTF8, 0, normNumber, 0, 0) != 0)
        trace.error(sNormNumberFailed);
    if (createFunction(database, sNormNumberCS, -1, SQLITE_UTF8, 0, normNumberCS, 0, 0) != 0)
        trace.error(sNormNumberFailed);
    if (createFunction(database, sRowCount, 2, SQLITE_UTF8, 0, rowCount, 0, 0) != 0)
        trace.error(sRowCountFailed);
    if (createFunction(database, sLast, -1, SQLITE_UTF8, 0, 0, lastStep, lastFinal) != 0)
        trace.error(sLastFailed);
}
