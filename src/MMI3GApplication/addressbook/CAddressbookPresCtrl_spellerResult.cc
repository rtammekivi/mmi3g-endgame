/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceSpellerResult __asm__("d_09cff4a4");
extern const CHBTraceInfo traceSpellerResult2nd __asm__("d_09cff498");
extern const char sSpellerResult[] __asm__("s_09681518");
extern const char sSpellerResult2nd[] __asm__("s_096814f4");

class CHBString;
class CAdbSpellerHitList;

class CAdbServiceStub {
public:
    void responseSpellerResult(const int &result, const CAdbSpellerHitList &hits, const int &totalHits,
        const CHBString &validChars, const CHBString &uniqueChars, const int &fullMatch) __asm__("FUN_0912509c");
    void responseSpellerResult2nd(const int &result, const CAdbSpellerHitList &hits, const int &totalHits,
        const CHBString &validChars, const CHBString &uniqueChars, const int &fullMatch) __asm__("FUN_09124e48");

private:
    char m_0[0x570 - 20];
};

class CAdbActionQueue {
public:
    void next() __asm__("FUN_08883070");
};

class CAddressbookPresCtrl {
public:
    void spellerResult(const int &result, const CAdbSpellerHitList &hits, const int &totalHits,
        const CHBString &validChars, const CHBString &uniqueChars, const int &fullMatch) __asm__("FUN_0887e238");
    void spellerResult2nd(const int &result, const CAdbSpellerHitList &hits, const int &totalHits,
        const CHBString &validChars, const CHBString &uniqueChars, const int &fullMatch) __asm__("FUN_0887e04c");

private:
    static void logSpellerResult(const CAdbSpellerHitList &hits, const int &totalHits, const CHBString &validChars,
        const CHBString &uniqueChars, const int &fullMatch) __asm__("FUN_0887df54");

    char m_0[20];
    CAdbServiceStub m_stub;
    CAdbActionQueue m_actions;
};

void CAddressbookPresCtrl::spellerResult2nd(const int &result, const CAdbSpellerHitList &hits, const int &totalHits,
    const CHBString &validChars, const CHBString &uniqueChars, const int &fullMatch)
{
    CHBTrace trace(&traceSpellerResult2nd);
    if (trace.isEnabled(64))
        trace.debug(sSpellerResult2nd);
    logSpellerResult(hits, totalHits, validChars, uniqueChars, fullMatch);
    m_stub.responseSpellerResult2nd(result, hits, totalHits, validChars, uniqueChars, fullMatch);
    m_actions.next();
}

void CAddressbookPresCtrl::spellerResult(const int &result, const CAdbSpellerHitList &hits, const int &totalHits,
    const CHBString &validChars, const CHBString &uniqueChars, const int &fullMatch)
{
    CHBTrace trace(&traceSpellerResult);
    if (trace.isEnabled(64))
        trace.debug(sSpellerResult);
    logSpellerResult(hits, totalHits, validChars, uniqueChars, fullMatch);
    m_stub.responseSpellerResult(result, hits, totalHits, validChars, uniqueChars, fullMatch);
    m_actions.next();
}
