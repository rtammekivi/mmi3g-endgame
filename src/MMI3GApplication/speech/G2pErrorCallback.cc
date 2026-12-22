/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CDiagnoseSpeechImpl.h"

extern const CHBTraceInfo tiG2pError __asm__("d_09ce2e18");
extern CDiagnoseSpeechImpl *diagnoseSpeech __asm__("d_09a383cc");
extern const char sG2pError5[] __asm__("d_0959e760");
extern const char sG2pError6[] __asm__("d_0959e79c");
extern const char sG2pError7[] __asm__("d_0959e7d8");
extern const char sG2pError8[] __asm__("d_0959e814");
extern const char sG2pError9[] __asm__("d_0959e850");
extern const char sG2pError10[] __asm__("d_0959e88c");
extern const char sG2pError11[] __asm__("d_0959e8c8");

extern const char sCallBackG2PError[] __asm__("s_0959e6d8");
extern const char sERSTEG2PERROREINTRAG[] __asm__("s_0959e6f4");
extern const char sZWEITEG2PERROREINTRAG[] __asm__("s_0959e70c");
extern const char sDRITTEG2PERROREINTRAG[] __asm__("s_0959e728");
extern const char sVIERTEG2PERROREINTRAG[] __asm__("s_0959e744");
extern const char sDASISTDER12G2PERROREINTRAG40[] __asm__("s_0959e904");
extern const char sDASISTDER13G2PERROREINTRAG40[] __asm__("s_0959e92c");
extern const char sDASISTDER14G2PERROREINTRAG40[] __asm__("s_0959e954");
extern const char sDASISTDER15G2PERROREINTRAG40[] __asm__("s_0959e994");
extern const char sDASISTDER16G2PERROREINTRAG40[] __asm__("s_0959e9d4");

int onG2pError(int error) __asm__("FUN_08600c88");

int onG2pError(int error)
{
    CHBTrace trace(&tiG2pError);
    trace.info(sCallBackG2PError, error);
    CHBString text;
    if (error == 1) {
        text += sERSTEG2PERROREINTRAG;
        diagnoseSpeech->reportG2pError(4, text);
    } else if (error == 2) {
        text += sZWEITEG2PERROREINTRAG;
        diagnoseSpeech->reportG2pError(4, text);
    } else if (error == 3) {
        text += sDRITTEG2PERROREINTRAG;
        diagnoseSpeech->reportG2pError(4, text);
    } else if (error == 4) {
        text += sVIERTEG2PERROREINTRAG;
        diagnoseSpeech->reportG2pError(4, text);
    } else if (error == 5) {
        text += sG2pError5;
        diagnoseSpeech->reportG2pError(4, text);
    } else if (error == 6) {
        text += sG2pError6;
        diagnoseSpeech->reportG2pError(4, text);
    } else if (error == 7) {
        text += sG2pError7;
        diagnoseSpeech->reportG2pError(4, text);
    } else if (error == 8) {
        text += sG2pError8;
        diagnoseSpeech->reportG2pError(4, text);
    } else if (error == 9) {
        text += sG2pError9;
        diagnoseSpeech->reportG2pError(4, text);
    } else if (error == 10) {
        text += sG2pError10;
        diagnoseSpeech->reportG2pError(4, text);
    } else if (error == 11) {
        text += sG2pError11;
        diagnoseSpeech->reportG2pError(4, text);
    } else if (error == 12) {
        text += sDASISTDER12G2PERROREINTRAG40;
        diagnoseSpeech->reportG2pError(4, text);
    } else if (error == 13) {
        text += sDASISTDER13G2PERROREINTRAG40;
        diagnoseSpeech->reportG2pError(4, text);
    } else if (error == 14) {
        text += sDASISTDER14G2PERROREINTRAG40;
        diagnoseSpeech->reportG2pError(4, text);
    } else if (error == 15) {
        text += sDASISTDER15G2PERROREINTRAG40;
        diagnoseSpeech->reportG2pError(4, text);
    } else {
        text += sDASISTDER16G2PERROREINTRAG40;
        diagnoseSpeech->reportG2pError(4, text);
    }
    return 1;
}
