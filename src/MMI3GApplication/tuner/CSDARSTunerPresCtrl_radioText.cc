/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CSDARSTunerPresCtrl.h"

extern const CHBTraceInfo tracePrintRadioText __asm__("d_09d04f7c");
extern const CHBTraceInfo traceProcessStatusRadioText __asm__("d_09d05054");
extern const char sRadioTextOfStation[] __asm__("s_096e7dbc");
extern const char sShortArtisName[] __asm__("s_096e7ddc");
extern const char sLongArtisName[] __asm__("s_096e7df8");
extern const char sFormat[] __asm__("s_096e7db0");
extern const char sArtisId[] __asm__("s_096e7e14");
extern const char sShortProgramTitle[] __asm__("s_096e7e30");
extern const char sLongProgramTitle[] __asm__("s_096e7e4c");
extern const char sProgramId[] __asm__("s_096e7e68");
extern const char sComposer[] __asm__("s_096e7e84");

const CHBString &hexText(const char *text) __asm__("FUN_08957854");

void CSDARSTunerPresCtrl::printRadioText(int index, const CSDARSRadioText &text)
{
    CHBTrace trace(&tracePrintRadioText);
    if (trace.isEnabled(64))
        trace.debug(sRadioTextOfStation, index, text.m_station);
    if (text.m_shortArtist.length() != 0) {
        if (trace.isEnabled(64))
            trace.debug(sShortArtisName, text.m_shortArtist.c_str());
    }
    if (text.m_longArtist.length() != 0) {
        if (trace.isEnabled(64))
            trace.debug(sLongArtisName, text.m_longArtist.c_str());
        if (trace.isEnabled(64))
            trace.debug(sFormat, hexText(text.m_longArtist.c_str()).c_str());
    }
    if (text.m_artistId.length() != 0) {
        if (trace.isEnabled(64))
            trace.debug(sArtisId, text.m_artistId.c_str());
    }
    if (text.m_shortTitle.length() != 0) {
        if (trace.isEnabled(64))
            trace.debug(sShortProgramTitle, text.m_shortTitle.c_str());
    }
    if (text.m_longTitle.length() != 0) {
        if (trace.isEnabled(64))
            trace.debug(sLongProgramTitle, text.m_longTitle.c_str());
        if (trace.isEnabled(64))
            trace.debug(sFormat, hexText(text.m_longTitle.c_str()).c_str());
    }
    if (text.m_programId.length() != 0) {
        if (trace.isEnabled(64))
            trace.debug(sProgramId, text.m_programId.c_str());
    }
    if (text.m_composer.length() != 0) {
        if (trace.isEnabled(64))
            trace.debug(sComposer, text.m_composer.c_str());
    }
}

void CSDARSTunerPresCtrl::processStatusRadioText()
{
    CHBTrace trace(&traceProcessStatusRadioText);
    if (status().m_audio == 2) {
        CRadioTextProperty *property = m_tuner->radioText();
        CSDARSRadioText &radioText = this->radioText();
        if ((unsigned char)property->m_station.getValue() != 255) {
            unsigned char station = property->m_station.getValue();
            const CHBString &shortArtist = property->m_texts[0].getValue();
            const CHBString &longArtist = property->m_texts[1].getValue();
            const CHBString &artistId = property->m_texts[2].getValue();
            const CHBString &shortTitle = property->m_texts[3].getValue();
            const CHBString &longTitle = property->m_texts[4].getValue();
            const CHBString &programId = property->m_texts[5].getValue();
            const CHBString &composer = property->m_texts[6].getValue();
            radioText.set(station, shortArtist, longArtist, artistId, shortTitle, longTitle, programId, composer);
            if (radioText.m_station == currentStation().m_number)
                m_storedRadioText = radioText;
            m_radioTexts[(unsigned char)property->m_station.getValue()] = radioText;
            printRadioText(0, radioText);
            CSPHSDARSTunerStub::notify(SDARS_NOTIFY_RADIO_TEXT);
        }
    }
}
