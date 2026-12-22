/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13CEncodingListC1Ev=0x080642b0 _ZN13CEncodingListD1Ev=0x0804d4b0 */
#include "CHBTraceMacros.h"
#include "CPMMEPlayerPresCtrlParts.h"

extern const CHBTraceInfo traceSelectLocale __asm__("d_09cf8390");
extern const char sSelectedLocale[] __asm__("s_095ee65c");
extern const char sRussian[] __asm__("s_095ec674");
extern const char sLatinDetection[] __asm__("s_095ee684");
extern const char sCyrillicDetection[] __asm__("s_095ee7b4");
extern const char sSetEncoding[] __asm__("s_095ee8cc");
extern const char sSetFallback[] __asm__("s_095ee8fc");
extern const char sMmeNotReady[] __asm__("s_095ee928");
extern const char sReadyStateInvalid[] __asm__("s_095ee970");
extern const char sBadLength[] __asm__("s_095ee9c4");

enum { LOCALE_COUNT = 8, ENCODING_COUNT = 10, LOCALE_LENGTH = 5 };
enum { READYSTATE_OPERATIONAL = 2, READYSTATE_BUSY = 3 };

extern const char *fallbackEncodings[LOCALE_COUNT] __asm__("d_09a39b3c");
extern const char *encodings[LOCALE_COUNT][ENCODING_COUNT] __asm__("d_09a39b5c");
extern const char *locales[LOCALE_COUNT] __asm__("d_09a39c9c");

int compareText(const char *a, const char *b) __asm__("FUN_0804bcd4");
void setDetectionOptions(const char *options, int flags) __asm__("FUN_0804a454");

void CPMMEPlayerPresCtrl::selectLocale(const CHBString &locale)
{
    CHBTrace trace(&traceSelectLocale);
    trace.info(sSelectedLocale, locale.c_str());
    if (locale != sRussian)
        setDetectionOptions(sLatinDetection, 0);
    else
        setDetectionOptions(sCyrillicDetection, 0);
    if (locale.length() == LOCALE_LENGTH) {
        for (int i = 0; i < LOCALE_COUNT; i++) {
            const char *name = locales[i];
            if (compareText(name, locale.c_str()) == 0) {
                CEncodingList list;
                for (int j = 0; j < ENCODING_COUNT; j++) {
                    if (!*encodings[i][j])
                        break;
                    trace.info(sSetEncoding, i, j, encodings[i][j]);
                    list.append(encodings[i][j]);
                }
                trace.info(sSetFallback, fallbackEncodings[i]);
                m_mediaStore->setEncodings(list, fallbackEncodings[i]);
            }
        }
        if (m_mediaStore->isReadyStateValid() == true) {
            int readyState = m_mediaStore->currentReadyState();
            if (readyState == READYSTATE_OPERATIONAL || readyState == READYSTATE_BUSY) {
                setLocale(locale);
            } else {
                m_isLocalePending = 1;
                m_pendingLocale = locale;
                trace.info(sMmeNotReady);
            }
        } else {
            m_isLocalePending = 1;
            m_pendingLocale = locale;
            trace.info(sReadyStateInvalid);
        }
        active().requestSetMenuLanguage(locale);
    } else {
        trace.info(sBadLength, locale.length());
    }
}
