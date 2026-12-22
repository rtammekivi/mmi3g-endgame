/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

class CKombiLanguage {
public:
    void construct(const CHBString &locale, int menuLanguage, int unitLanguage, int speechLanguage) __asm__("FUN_08864cd8");

    CHBString m_locale;
    int m_menuLanguage;
    int m_unitLanguage;
    int m_speechLanguage;
};

extern CKombiLanguage kombiLanguages[18] __asm__("d_09cfe6e8");
extern const char localeDeDe[] __asm__("s_09675734");
extern const char localeEnGb[] __asm__("s_0967573c");
extern const char localeFrFr[] __asm__("s_09675744");
extern const char localeEsEs[] __asm__("s_0967574c");
extern const char localeItIt[] __asm__("s_09675754");
extern const char localePtPt[] __asm__("s_0967575c");
extern const char localeNlNl[] __asm__("s_09675764");
extern const char localeRuRu[] __asm__("s_0967576c");
extern const char localeEnSa[] __asm__("s_09675774");
extern const char localeEnUs[] __asm__("s_0967577c");
extern const char localeFrCa[] __asm__("s_09675784");
extern const char localeEsUs[] __asm__("s_0967578c");
extern const char localeJaJp[] __asm__("s_09675794");
extern const char localeEnJp[] __asm__("s_0967579c");
extern const char localeZhCn[] __asm__("s_096757a4");
extern const char localeEnCn[] __asm__("s_096757ac");
extern const char localeKoKr[] __asm__("s_096757b4");
extern const char localeEnKr[] __asm__("s_096757bc");

extern const CHBTraceInfo traceProcessLogDevInfoEvent __asm__("d_09cfe8bc");
extern const char nameProcessLogDevInfoEvent[] __asm__("s_096751d8");
extern const CHBTraceInfo tracePrintSServiceInformation __asm__("d_09cfe8b0");
extern const char namePrintSServiceInformation[] __asm__("s_09675230");
extern const CHBTraceInfo tracePrintSOilInspectionService __asm__("d_09cfe8a4");
extern const char namePrintSOilInspectionService[] __asm__("s_09675288");
extern const CHBTraceInfo tracePrintInspectionReset __asm__("d_09cfe898");
extern const char namePrintInspectionReset[] __asm__("s_096752e4");
extern const CHBTraceInfo tracePrintSClockDate __asm__("d_09cfe88c");
extern const char namePrintSClockDate[] __asm__("s_09675338");
extern const CHBTraceInfo tracePrintSClockTime __asm__("d_09cfe880");
extern const char namePrintSClockTime[] __asm__("s_09675388");
extern const CHBTraceInfo tracePrintSClockModus __asm__("d_09cfe874");
extern const char namePrintSClockModus[] __asm__("s_096753d8");
extern const CHBTraceInfo tracePrintSBordComputerDisplayData __asm__("d_09cfe868");
extern const char namePrintSBordComputerDisplayData[] __asm__("s_09675428");
extern const CHBTraceInfo tracePrintSResetBCParam __asm__("d_09cfe85c");
extern const char namePrintSResetBCParam[] __asm__("s_09675488");
extern const CHBTraceInfo tracePrintSBCWarningSpeed __asm__("d_09cfe850");
extern const char namePrintSBCWarningSpeed[] __asm__("s_096754dc");
extern const CHBTraceInfo tracePrintSBCCapabilities __asm__("d_09cfe844");
extern const char namePrintSBCCapabilities[] __asm__("s_09675530");
extern const CHBTraceInfo tracePrintSSIACapabilities __asm__("d_09cfe838");
extern const char namePrintSSIACapabilities[] __asm__("s_09675584");
extern const CHBTraceInfo tracePrintSSettingsCapabilities __asm__("d_09cfe82c");
extern const char namePrintSSettingsCapabilities[] __asm__("s_096755dc");
extern const CHBTraceInfo tracePrintSendMethodStatus __asm__("d_09cfe820");
extern const char namePrintSendMethodStatus[] __asm__("s_09675638");
extern const CHBTraceInfo traceProcessConnected __asm__("d_09cfe814");
extern const char nameProcessConnected[] __asm__("s_09675690");
extern const CHBTraceInfo traceProcessDisconnected __asm__("d_09cfe808");
extern const char nameProcessDisconnected[] __asm__("s_096756e0");

void staticInitCarKombiBaseHandler(int initialize, int priority) __asm__("FUN_08865c80");

void staticInitCarKombiBaseHandler(int initialize, int priority)
{
    int k = 0xffff;
    int first = priority == k;
    int starting = initialize == 1;
    int g = first & starting;
    if (int c = g)
        traceInfoInit(&traceProcessLogDevInfoEvent, nameProcessLogDevInfoEvent);
    if (int c = g)
        traceInfoInit(&tracePrintSServiceInformation, namePrintSServiceInformation);
    if (int c = g)
        traceInfoInit(&tracePrintSOilInspectionService, namePrintSOilInspectionService);
    if (int c = g)
        traceInfoInit(&tracePrintInspectionReset, namePrintInspectionReset);
    if (int c = g)
        traceInfoInit(&tracePrintSClockDate, namePrintSClockDate);
    if (int c = g)
        traceInfoInit(&tracePrintSClockTime, namePrintSClockTime);
    if (int c = g)
        traceInfoInit(&tracePrintSClockModus, namePrintSClockModus);
    if (int c = g)
        traceInfoInit(&tracePrintSBordComputerDisplayData, namePrintSBordComputerDisplayData);
    if (int c = g)
        traceInfoInit(&tracePrintSResetBCParam, namePrintSResetBCParam);
    if (int c = g)
        traceInfoInit(&tracePrintSBCWarningSpeed, namePrintSBCWarningSpeed);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&tracePrintSBCCapabilities, namePrintSBCCapabilities);
    if (int c = g)
        traceInfoInit(&tracePrintSSIACapabilities, namePrintSSIACapabilities);
    if (int c = g)
        traceInfoInit(&tracePrintSSettingsCapabilities, namePrintSSettingsCapabilities);
    if (int c = g)
        traceInfoInit(&tracePrintSendMethodStatus, namePrintSendMethodStatus);
    if (int c = g)
        traceInfoInit(&traceProcessConnected, nameProcessConnected);
    if (int c = g)
        traceInfoInit(&traceProcessDisconnected, nameProcessDisconnected);
    if (int c = g) {
        kombiLanguages[0].construct(localeDeDe, 0, 0, 0);
        kombiLanguages[1].construct(localeEnGb, 1, 1, 1);
        kombiLanguages[2].construct(localeFrFr, 3, 3, 3);
        kombiLanguages[3].construct(localeEsEs, 5, 5, 5);
        kombiLanguages[4].construct(localeItIt, 4, 4, 4);
        kombiLanguages[5].construct(localePtPt, 6, 6, 6);
        kombiLanguages[6].construct(localeNlNl, 14, 13, 14);
        kombiLanguages[7].construct(localeRuRu, 8, 16, 8);
        kombiLanguages[8].construct(localeEnSa, 1, 1, 1);
        kombiLanguages[9].construct(localeEnUs, 2, 2, 2);
        kombiLanguages[10].construct(localeFrCa, 3, 3, 3);
        kombiLanguages[11].construct(localeEsUs, 5, 5, 5);
        kombiLanguages[12].construct(localeJaJp, 16, 15, 16);
        kombiLanguages[13].construct(localeEnJp, 1, 1, 1);
        kombiLanguages[14].construct(localeZhCn, 15, 14, 15);
        kombiLanguages[15].construct(localeEnCn, 1, 1, 1);
        kombiLanguages[16].construct(localeKoKr, 15, 14, 15);
        kombiLanguages[17].construct(localeEnKr, 1, 1, 1);
    }
    int stopping = initialize == 0;
    g = first & stopping;
    if (int c = g) {
        CKombiLanguage *language = kombiLanguages + 18;
        for (;;) {
            if (language == kombiLanguages)
                break;
            --language;
            language->m_locale.~CHBString();
        }
    }
    k = 0xffff;
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceProcessDisconnected);
    if (int c = g)
        traceInfoFini(&traceProcessConnected);
    if (int c = g)
        traceInfoFini(&tracePrintSendMethodStatus);
    if (int c = g)
        traceInfoFini(&tracePrintSSettingsCapabilities);
    if (int c = g)
        traceInfoFini(&tracePrintSSIACapabilities);
    if (int c = g)
        traceInfoFini(&tracePrintSBCCapabilities);
    if (int c = g)
        traceInfoFini(&tracePrintSBCWarningSpeed);
    if (int c = g)
        traceInfoFini(&tracePrintSResetBCParam);
    if (int c = g)
        traceInfoFini(&tracePrintSBordComputerDisplayData);
    if (int c = g)
        traceInfoFini(&tracePrintSClockModus);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&tracePrintSClockTime);
    if (int c = g)
        traceInfoFini(&tracePrintSClockDate);
    if (int c = g)
        traceInfoFini(&tracePrintInspectionReset);
    if (int c = g)
        traceInfoFini(&tracePrintSOilInspectionService);
    if (int c = g)
        traceInfoFini(&tracePrintSServiceInformation);
    if (int c = g)
        traceInfoFini(&traceProcessLogDevInfoEvent);
}
