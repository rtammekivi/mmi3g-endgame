/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo tiResponse __asm__("d_09ce33e4");

extern const char sResponseSetRelease[] __asm__("s_095abc88");
extern const char sResponseSetRelease2[] __asm__("s_095abca4");
extern const char sResponseSetTargetLanguage[] __asm__("s_095abcf0");
extern const char sResponseCheckConsistencyDEPRECATED[] __asm__("s_095abdcc");
extern const char sNotInitialised[] __asm__("s_095abe28");
extern const char sOK[] __asm__("s_095abbcc");
extern const char sReadError[] __asm__("s_095abe3c");
extern const char sWriteError[] __asm__("s_095abe48");
extern const char sCryptoError[] __asm__("s_095abe54");
extern const char sAlgorithmUnknown[] __asm__("s_095abe60");
extern const char sUnknownError[] __asm__("s_095abe74");
extern const char sResponseEncryptFile[] __asm__("s_095abe84");
extern const char sResponseDecryptFile[] __asm__("s_095abec8");
extern const char sNotInitialized[] __asm__("s_095abee8");
extern const char sCONSISTENCYOK[] __asm__("s_095abefc");
extern const char sCONSISTENCYIMAGELAYOUT[] __asm__("s_095abf0c");
extern const char sCONSISTENCYAPPDEAD[] __asm__("s_095abf28");
extern const char sCONSISTENCYEMERGENCYDEAD[] __asm__("s_095abf40");
extern const char sCONSISTENCYIOCBOLO[] __asm__("s_095abf5c");
extern const char sResponseCheckConsistencyExStartSwdlAllowedIn[] __asm__("s_095abf74");

class CSPHSwdlSelectionStub {
public:
    void responseSetRelease(const int &result, const CHBString &release) __asm__("FUN_0872a8fc");
    void responseSetTargetLanguage(const unsigned char &result) __asm__("FUN_0872a7cc");
    void responseCheckConsistency(const int &result) __asm__("FUN_0872a674");
    void responseEncryptFile(const CHBString &file, const int &result) __asm__("FUN_0872a530");
    void responseDecryptFile(const CHBString &file, const int &result) __asm__("FUN_0872a278");
    void responseCheckConsistencyEx(const int &result, const int &startSwdlAllowed, const CHBString &info,
                                    const int &detail) __asm__("FUN_0872a1ac");
};

class CSPHSwdlSelectionStubDebug : public CSPHSwdlSelectionStub {
public:
    CHBString metainfoResultToString(int result) __asm__("FUN_0862f88c");
    CHBString consistencyResultToString(int result) __asm__("FUN_0862fb50");
    CHBString cryptoResultToString(int result) __asm__("FUN_0862fd10");
    CHBString consistencyExResultToString(int result) __asm__("FUN_0862ff60");
    void responseSetRelease(const int &result, const CHBString &release) __asm__("FUN_0862f9b8");
    void responseSetTargetLanguage(const unsigned char &result, const CHBString &language) __asm__("FUN_0862fadc");
    void responseCheckConsistency(const int &result) __asm__("FUN_0862fc2c");
    void responseEncryptFile(const CHBString &file, const int &result) __asm__("FUN_0862fdb4");
    void responseDecryptFile(const CHBString &file, const int &result) __asm__("FUN_0862fec4");
    void responseCheckConsistencyEx(const int &result, const int &startSwdlAllowed, const CHBString &info,
                                    const int &detail) __asm__("FUN_0862fff8");
};

void CSPHSwdlSelectionStubDebug::responseSetRelease(const int &result, const CHBString &release)
{
    CHBTrace trace(&tiResponse);
    if (result == 1) {
        if (trace.isEnabled(64))
            trace.debug(sResponseSetRelease, metainfoResultToString(result).c_str());
    } else {
        if (trace.isEnabled(64))
            trace.debug(sResponseSetRelease2, metainfoResultToString(result).c_str(), release.c_str());
    }
    CSPHSwdlSelectionStub::responseSetRelease(result, release);
}

void CSPHSwdlSelectionStubDebug::responseSetTargetLanguage(const unsigned char &result, const CHBString &language)
{
    CHBTrace trace(&tiResponse);
    if (trace.isEnabled(64))
        trace.debug(sResponseSetTargetLanguage, result, language.c_str());
    CSPHSwdlSelectionStub::responseSetTargetLanguage(result);
}

void CSPHSwdlSelectionStubDebug::responseCheckConsistency(const int &result)
{
    CHBTrace trace(&tiResponse);
    if (trace.isEnabled(64))
        trace.debug(sResponseCheckConsistencyDEPRECATED, result,
                    consistencyResultToString(result).c_str());
    CSPHSwdlSelectionStub::responseCheckConsistency(result);
}

CHBString CSPHSwdlSelectionStubDebug::cryptoResultToString(int result)
{
    if (result == 0)
        return CHBString(sNotInitialised);
    if (result == 1)
        return CHBString(sOK);
    if (result == 2)
        return CHBString(sReadError);
    if (result == 3)
        return CHBString(sWriteError);
    if (result == 4)
        return CHBString(sCryptoError);
    if (result == 5)
        return CHBString(sAlgorithmUnknown);
    return CHBString(sUnknownError);
}

void CSPHSwdlSelectionStubDebug::responseEncryptFile(const CHBString &file, const int &result)
{
    CHBTrace trace(&tiResponse);
    if (trace.isEnabled(64))
        trace.debug(sResponseEncryptFile, file.c_str(), cryptoResultToString(result).c_str());
    CSPHSwdlSelectionStub::responseEncryptFile(file, result);
}

void CSPHSwdlSelectionStubDebug::responseDecryptFile(const CHBString &file, const int &result)
{
    CHBTrace trace(&tiResponse);
    if (trace.isEnabled(64))
        trace.debug(sResponseDecryptFile, file.c_str(), cryptoResultToString(result).c_str());
    CSPHSwdlSelectionStub::responseDecryptFile(file, result);
}

CHBString CSPHSwdlSelectionStubDebug::consistencyExResultToString(int result)
{
    CHBString text;
    if (result == 0)
        text.append(sNotInitialized);
    else if (result == 1)
        text.append(sCONSISTENCYOK);
    else if (result == 2)
        text.append(sCONSISTENCYIMAGELAYOUT);
    else if (result == 3)
        text.append(sCONSISTENCYAPPDEAD);
    else if (result == 4)
        text.append(sCONSISTENCYEMERGENCYDEAD);
    else if (result == 5)
        text.append(sCONSISTENCYIOCBOLO);
    return text;
}

void CSPHSwdlSelectionStubDebug::responseCheckConsistencyEx(const int &result, const int &startSwdlAllowed,
                                                            const CHBString &info, const int &detail)
{
    CHBTrace trace(&tiResponse);
    if (trace.isEnabled(64))
        trace.debug(sResponseCheckConsistencyExStartSwdlAllowedIn,
                    consistencyExResultToString(result).c_str(), result, startSwdlAllowed, info.c_str(), detail);
    CSPHSwdlSelectionStub::responseCheckConsistencyEx(result, startSwdlAllowed, info, detail);
}
