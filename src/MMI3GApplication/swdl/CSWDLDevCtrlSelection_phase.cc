/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN14CSwdlInputFileC1Ev=0x086e6200 _ZN14CSwdlInputFileD1Ev=0x086e6554 _ZN15CSwdlOutputFileC1Ev=0x086e4808 _ZN15CSwdlOutputFileD1Ev=0x086e5bfc */
#include "CHBTrace.h"
#include "CSWDLDevCtrlSelection.h"
#include "CSwdlFile.h"

extern const CHBTraceInfo traceUpdatePhase __asm__("d_09ce3138");
extern const char textImportFailed[] __asm__("s_095a5a54");
extern const char msgFirstPhase[] __asm__("s_095a662c");
extern const char msgSecondPhase[] __asm__("s_095a6660");
extern const char msgThirdPhase[] __asm__("s_095a6670");
extern const char msgFourthPhase[] __asm__("s_095a6680");
extern const char msgLanguageOnly[] __asm__("s_095a6690");
extern const char msgBothFiles[] __asm__("s_095a66c0");
extern const char backupSuffix[] __asm__("s_095a6714");
extern const char msgNoUpdate[] __asm__("s_095a6728");

int CSWDLDevCtrlSelection::updatePhase(int checkLanguage)
{
    CHBTrace trace(&traceUpdatePhase);
    CSwdlInputFile input;
    int hasUpdate = input.exists(updateFile(), 0);
    int hasLanguage = 0;
    if (checkLanguage)
        hasLanguage = input.exists(languageFile(), 0);
    if (hasUpdate) {
        if (!hasLanguage) {
            if (!importUpdateFile()) {
                showPopup(9, 0, textImportFailed);
                return 0;
            }
            if (!m_isNewDsi) {
                trace.info(msgFirstPhase);
                return 1;
            }
            if (isSecondPhase()) {
                trace.info(msgSecondPhase);
                return 2;
            }
            if (isThirdPhase()) {
                trace.info(msgThirdPhase);
                return 3;
            }
            trace.info(msgFourthPhase);
            return 4;
        }
    }
    if (checkLanguage) {
        if (hasLanguage) {
            if (!hasUpdate) {
                trace.info(msgLanguageOnly, checkLanguage, hasUpdate, hasLanguage);
            } else {
                trace.info(msgBothFiles, checkLanguage, hasUpdate, hasLanguage);
                backupUpdateFile(backupSuffix);
                hasUpdate = input.exists(updateFile(), 0);
            }
            if (!hasUpdate) {
                CSwdlOutputFile output;
                output.remove(languageFile());
            }
            return 1;
        }
    }
    do {
        trace.info(msgNoUpdate, checkLanguage, hasUpdate, hasLanguage);
    } while (0);
    return 1;
}
