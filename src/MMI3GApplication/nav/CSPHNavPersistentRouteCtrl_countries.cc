/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CCountryTranslationC1Ev=0x08586214 _ZN19CCountryTranslationD1Ev=0x08586230 */
#include "CSPHNavPersistentRouteCtrl.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceLocations __asm__("d_09ce0bac");
extern const char s_addCountryTranslation[] __asm__("s_0956d714");
extern const char s_newList[] __asm__("s_0956d794");
extern const char s_listEntry[] __asm__("s_0956d7e4");

void CSPHNavPersistentRouteCtrl::addCountryTranslation(const CHBString &abbreviation, const CHBString &country,
                                                       const CHBString &language, const CHBString &translation)
{
    CHBTrace trace(&traceLocations);
    if (trace.isEnabled(64))
        trace.debug(s_addCountryTranslation, abbreviation.c_str(), country.c_str(), language.c_str(), translation.c_str());
    int isNew = 1;
    for (int i = 0; i < m_countries.count(); i++) {
        if (m_countries[i].m_country == country && m_countries[i].m_language == language) {
            if (m_countries[i].m_translation == translation)
                isNew = 0;
        }
    }
    if (isNew) {
        CCountryTranslation entry;
        entry.m_abbreviation = abbreviation;
        entry.m_country = country;
        entry.m_language = language;
        entry.m_translation = translation;
        if (m_countries.count() > 9)
            m_countries.remove(0, 0);
        m_countries.append(entry);
    }
    if (trace.isEnabled(8)) {
        if (trace.isEnabled(64))
            trace.debug(s_newList);
        for (int i = 0; i < m_countries.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(s_listEntry, i + 1, m_countries.count(), m_countries[i].m_abbreviation.c_str(),
                            m_countries[i].m_country.c_str(), m_countries[i].m_translation.c_str(),
                            m_countries[i].m_language.c_str());
        }
    }
}
