/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -DCHBSTRING_IMPL -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 d_09a31390=0x09a31390 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo syncFileNameTrace __asm__("d_09cdaac0");
extern const CHBString separator __asm__("d_09cdaabc");
extern const CHBString doubleSeparator __asm__("d_09cdaab8");

extern const char sDuplicatesRemoved[] __asm__("s_094fee30");
extern const char sStripStart[] __asm__("s_094fee68");
extern const char sStripStep[] __asm__("s_094fee9c");
extern const char sCreate[] __asm__("s_094feee8");
extern const char sCreated[] __asm__("s_094fef0c");

CHBString &hbReplaceAll(CHBString &s, const CHBString &from, const CHBString &to) __asm__("FUN_08078e7c");

CHBString removeDuplicateSeparators(const CHBString &str) __asm__("FUN_083e7b30");
CHBString stripLeadingSeparators(const CHBString &str) __asm__("FUN_083e7bec");
bool hasFolder(const CHBString &str) __asm__("FUN_083e7d3c");
bool startsWithSeparator(const CHBString &str) __asm__("FUN_083e7e18");
CHBString createMMESyncFileName(const CHBString &str) __asm__("FUN_083e7e80");

CHBString removeDuplicateSeparators(const CHBString &str)
{
    CHBTrace trace(&syncFileNameTrace);
    CHBString modifiedString(str);
    while (modifiedString.end() != modifiedString.find(doubleSeparator))
        modifiedString = hbReplaceAll(modifiedString, doubleSeparator, separator);
    trace.info(sDuplicatesRemoved, str.c_str(), modifiedString.c_str());
    return modifiedString;
}

CHBString stripLeadingSeparators(const CHBString &str)
{
    CHBTrace trace(&syncFileNameTrace);
    CHBString modifiedString(str);
    CHBStringIterator startPos = modifiedString.begin();
    CHBStringIterator slashPos = modifiedString.find(separator);
    trace.info(sStripStart, *startPos, *slashPos);
    while (startPos == slashPos && *startPos == separator.charAt(0)) {
        modifiedString = modifiedString.mid(startPos + 1);
        startPos = modifiedString.begin();
        slashPos = modifiedString.find(separator);
        trace.info(sStripStep, *startPos, *slashPos, modifiedString.c_str());
    }
    return modifiedString;
}

bool hasFolder(const CHBString &str)
{
    CHBTrace trace(&syncFileNameTrace);
    CHBStringIterator slashPos = str.findLast(separator);
    return str.end() != slashPos && str.begin() != slashPos && str.end() != slashPos++;
}

bool startsWithSeparator(const CHBString &str)
{
    CHBTrace trace(&syncFileNameTrace);
    CHBStringIterator slashPos = str.find(separator);
    return str.begin() == slashPos;
}

CHBString createMMESyncFileName(const CHBString &str)
{
    CHBTrace trace(&syncFileNameTrace);
    trace.info(sCreate, str.c_str());
    CHBString syncFilename(str);
    if (hasFolder(str)) {
        if (!startsWithSeparator(str))
            syncFilename = separator + syncFilename;
    } else {
        syncFilename = stripLeadingSeparators(syncFilename);
    }
    syncFilename = removeDuplicateSeparators(syncFilename);
    trace.info(sCreated, syncFilename.c_str());
    return syncFilename;
}
