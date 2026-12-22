/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CNavLocationD2Ev=0x080ff20c _ZN14CNavStringListC1ERKS_=0x0806c508 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN17CGSNavDescriptionC1ERK12CNavLocation=0x08343194 _ZN19CGSNavParameterListC1Ev=0x0868ada4 _ZN19CGSNavParameterListD1Ev=0x0868a6d4 _ZN22CGSNavFilteredLocationC1ERK12CNavLocation=0x08dbc8c4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGSNavCurrentLD.h"
#include "CGSNavFile.h"

extern const CHBTraceInfo traceInfo __asm__("d_09d0f9c4");
extern const char getFileText[] __asm__("s_09850564");
extern const char setOptionsFormat[] __asm__("s_098505bc");
extern const char spellText[] __asm__("s_098505e4");
extern const char usaText[] __asm__("s_098505ec");
extern const char streetFirstText[] __asm__("s_098505f0");
extern const char eceText[] __asm__("s_09850618");
extern const char cityFirstText[] __asm__("s_0985061c");

void CGSNavCtrl::setLocation(const CNavLocation &location, int isForced)
{
    CGSNavFilteredLocation filtered(location);
    m_isLocationSet.set(1);
    if (m_location.location()->isEmpty() || isForced)
        *m_location.location() = CGSNavDescription(filtered);
    m_isLocationSet.set(0);
    if (m_location.location()->isEmpty() || isForced)
        *m_location.location() = CGSNavDescription(filtered);
    updateDestinationState(6);
    stubSlot37();
}

void CGSNavCtrl::requestSP_getFileFromDBID(const CHBString &id, const CNavStringList &formats, const CHBString &language, const CHBString &name, const CHBString &options)
{
    CHBTrace trace(&traceInfo);
    trace.info(getFileText);
    int token = createToken();
    m_fileInfo.command()->setId(token);
    CHBString path = m_lastDestinationsName + name;
    m_fileInfo.set(id, formats, language, path, options);
    m_fileState.enter();
}

void CGSNavCtrl::requestSP_setOptions(const CHBString &options)
{
    CHBTrace trace(&traceInfo);
    trace.info(setOptionsFormat, options.c_str());
    CGSNavParameterList parameters;
    CHBString text(options);
    parseParameters(this, text, parameters);
    while (parameters.count() > 0) {
        if (parameters[0].m_name == CHBString(spellText)) {
            if (parameters[0].m_text == CHBString(usaText)) {
                m_strategy.set(m_strategies[0]);
                trace.info(streetFirstText);
            } else if (parameters[0].m_text == CHBString(eceText)) {
                m_strategy.set(m_strategies[1]);
                trace.info(cityFirstText);
            }
        }
        parameters.remove(0, 0);
    }
}
