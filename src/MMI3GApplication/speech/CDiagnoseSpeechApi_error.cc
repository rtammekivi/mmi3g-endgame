/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CDiagnoseSpeechApi.h"

extern const CHBTraceInfo tiErrorCode __asm__("d_09ce2f80");
extern const char *const errorNames[8] __asm__("d_09a383e0");

extern const char sCDiagnoseSpeechApiGetErrorCodeResultCodeGcfS[] __asm__("s_095a10d8");
extern const char sResult[] __asm__("s_095a111c");
extern const char sCDiagnoseSpeechApiGetErrorCodeParserError[] __asm__("s_095a1124");
extern const char sCDiagnoseSpeechApiGetErrorCodeResultCode[] __asm__("s_095a1154");

int compareName(const char *a, const char *b) __asm__("FUN_0804b60c");
int findString(CSssField *event, const char *name, const char **value) __asm__("FUN_0804beb0");

int CDiagnoseSpeechApi::errorCode(CSssField *event)
{
    const char *text = 0;
    int code = 1;
    CHBTrace trace(&tiErrorCode);
    if (!event) {
        trace.info(sCDiagnoseSpeechApiGetErrorCodeResultCodeGcfS);
        code = 5;
    } else if (findString(event, sResult, &text)) {
        trace.info(sCDiagnoseSpeechApiGetErrorCodeParserError);
        code = 5;
    } else {
        for (int i = 0; i < 8; i++) {
            if (compareName(errorNames[i], text) == 0) {
                code = i;
                break;
            }
        }
    }
    if (code != 1 && text)
        trace.info(sCDiagnoseSpeechApiGetErrorCodeResultCode, text);
    return code;
}
