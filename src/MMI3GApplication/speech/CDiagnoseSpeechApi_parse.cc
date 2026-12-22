/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 */
#include "CHBTrace.h"
#include "CDiagnoseSpeechApi.h"

extern const CHBTraceInfo tiParseRecognition __asm__("d_09ce2f08");

extern const char sCDiagnoseSpeechApiParseDsrStartRecogParserIs[] __asm__("s_095a0144");
extern const char sMSG[] __asm__("s_095a15e4");
extern const char sCDiagnoseSpeechApiParseDsrStartRecogNotAbleT[] __asm__("s_095a0184");
extern const char sDSRInitialize[] __asm__("s_095a15e8");
extern const char sDSRGetRecogResultParamUTTERANCESCORE[] __asm__("s_095a15f8");
extern const char sDSRGetRecogResultParamUTTERANCESCORE2[] __asm__("s_095a1624");
extern const char sCDiagnoseSpeechApiParseDsrStartRecogNotAbleT2[] __asm__("s_095a1654");
extern const char sDSRGetRecogResultUtterances[] __asm__("s_095a1698");
extern const char sText5f[] __asm__("s_095a16b8");
extern const char sDSRGetTEPPhonetic[] __asm__("s_095a16bc");
extern const char sCDiagnoseSpeechApiDSRGetTEPPhoneticErrorG2PI[] __asm__("s_095a16d0");
extern const char sDSRGetTEPPhoneticDsrFGetTEPhoneticErrorAutom[] __asm__("s_095a1708");
extern const char sCDiagnoseSpeechApiParseDsrStartRecogNotAbleT3[] __asm__("s_095a177c");
extern const char sDSRTextEnroll[] __asm__("s_095a17d4");
extern const char sCDiagnoseSpeechApiDSRTextEnrollErrorG2PInfo[] __asm__("s_095a17e4");
extern const char sDSRTextEnrollDsrFAddPatternErrorAutomaticTra[] __asm__("s_095a1830");
extern const char sDSRTextEnrollDsrFAddPatternErrorAutomaticTra2[] __asm__("s_095a187c");
extern const char sDSRTextEnrollDsrFAddPatternErrorPatternNumbe[] __asm__("s_095a18e8");
extern const char sCDiagnoseSpeechApiParseDsrStartRecogNotAbleT4[] __asm__("s_095a1930");

struct CPhoneticPrefix {
    char m_text[17];
};

struct CEnrollPrefix {
    char m_text[19];
};

extern const CPhoneticPrefix phoneticPrefix __asm__("s_095a1768");
extern const CEnrollPrefix enrollPrefix __asm__("s_095a181c");

int findText(CSssField *event, const char *name, const char **value) __asm__("FUN_0804b874");
unsigned textLength(const char *s) __asm__("FUN_0804cc08");
int compareText(const char *a, const char *b, unsigned size) __asm__("FUN_0804b0cc");
unsigned messageLength(const char *s) __asm__("FUN_08048f00");
int compareMessage(const char *a, const char *b, unsigned size) __asm__("FUN_08049440");
extern "C" int scanText(const char *s, const char *format, ...) __asm__("FUN_0804b4d8");

int CDiagnoseSpeechApi::parseStartRecognition(CSssField *event, CDiagnoseSpeechListener *listener)
{
    char utterance[101];
    char phonetic[41];
    int error = 0;
    unsigned i = 0;
    const char *message = 0;
    int result = 1;
    int score = 0;
    const char *text;
    unsigned length;
    unsigned start;
    CHBTrace trace(&tiParseRecognition);
    if ((!event || !listener) != 0) {
        trace.error(sCDiagnoseSpeechApiParseDsrStartRecogParserIs);
        return 0;
    }
    error = findText(event, sMSG, &message);
    if (error) {
        trace.error(sCDiagnoseSpeechApiParseDsrStartRecogNotAbleT);
    } else if (compareText(sDSRInitialize, message, textLength(sDSRInitialize)) == 0) {
    } else if (compareText(sDSRGetRecogResultParamUTTERANCESCORE, message, textLength(sDSRGetRecogResultParamUTTERANCESCORE)) == 0) {
        if (scanText(message, sDSRGetRecogResultParamUTTERANCESCORE2, &score) == 0)
            trace.error(sCDiagnoseSpeechApiParseDsrStartRecogNotAbleT2);
        else
            result = listener->storeUtteranceScore(score);
    } else if (compareText(sDSRGetRecogResultUtterances, message, textLength(sDSRGetRecogResultUtterances)) == 0) {
        text = message + textLength(sDSRGetRecogResultUtterances) + textLength(sText5f);
        while (text && *text != '"' && *text != ',' && (*text && i < 100) != 0) {
            utterance[i] = *text++;
            i++;
        }
        utterance[i] = 0;
        result = listener->storeUtterance(utterance);
    } else if (compareMessage(sDSRGetTEPPhonetic, message, messageLength(sDSRGetTEPPhonetic)) == 0) {
        trace.info(sCDiagnoseSpeechApiDSRGetTEPPhoneticErrorG2PI);
        length = messageLength(message);
        start = messageLength(sDSRGetTEPPhoneticDsrFGetTEPhoneticErrorAutom);
        CPhoneticPrefix prefix = phoneticPrefix;
        if (length < start) {
            trace.error(sCDiagnoseSpeechApiParseDsrStartRecogNotAbleT3);
        } else {
            text = message + start;
            length -= start;
            for (unsigned k = 0; k < textLength(prefix.m_text); k++)
                phonetic[i++] = prefix.m_text[k];
            while (text && *text && length-- && i < 40) {
                phonetic[i++] = *text++;
                if (text[-1] == 'd' && text[0] == ' ' && text[1] == ' ' && text[2] == ')')
                    break;
            }
            phonetic[i] = 0;
            utterance[i] = 0;
            result = listener->storeG2pError(phonetic);
        }
    } else if (compareMessage(sDSRTextEnroll, message, messageLength(sDSRTextEnroll)) == 0) {
        trace.info(sCDiagnoseSpeechApiDSRTextEnrollErrorG2PInfo);
        CEnrollPrefix prefix = enrollPrefix;
        length = messageLength(message);
        if (compareMessage(sDSRTextEnrollDsrFAddPatternErrorAutomaticTra, message, messageLength(sDSRTextEnrollDsrFAddPatternErrorAutomaticTra)) == 0)
            start = messageLength(sDSRTextEnrollDsrFAddPatternErrorAutomaticTra2);
        else
            start = messageLength(sDSRTextEnrollDsrFAddPatternErrorPatternNumbe);
        if (length < start) {
            trace.error(sCDiagnoseSpeechApiParseDsrStartRecogNotAbleT4);
        } else {
            text = message + start;
            i = 0;
            length -= start;
            for (unsigned k = 0; k < textLength(prefix.m_text); k++)
                phonetic[i++] = prefix.m_text[k];
            while (text && *text && length-- && i < 40) {
                phonetic[i++] = *text++;
                if (text[-1] == '.' && text[0] == ' ' && text[1] == 'L' && text[2] == 'i')
                    break;
            }
            phonetic[i] = 0;
            utterance[i] = 0;
            result = listener->storeG2pError(phonetic);
        }
    }
    return result;
}
