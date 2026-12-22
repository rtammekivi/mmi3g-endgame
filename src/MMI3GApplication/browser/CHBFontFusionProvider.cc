/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CFontListBaseD2Ev=0x0805f374 _ZN15CFontNumberListD1Ev=0x0804d504 _ZN15CFontStringListD1Ev=0x0804d4b0 _ZN15CHBFontProviderD2Ev=0x083bf8d4 _ZN21CHBFontFusionProviderD0Ev=0x083c05b8 _ZN21CHBFontFusionProviderD1Ev=0x083c06ec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV21CHBFontFusionProvider=0x094f1fd8 _ZdlPv=0x0807e414 Delete_InputStream=0x080496fc DeleteT2K=0x0804a2e8 FF_Delete_sfntClass=0x0804c524 tsi_DeleteMemhandler=0x08049504 */
#include "CHBFontFusionProvider.h"

extern const char s_wrongParameters[] __asm__("s_094f210c");
extern const char s_noScaler[] __asm__("s_094f212c");
extern const char s_invalidScaler[] __asm__("s_094f22d0");
extern const char s_wrongFont[] __asm__("s_094f22f0");

extern const CHBTraceInfo traceMetrics __asm__("d_09cd9abc");
extern const CHBTraceInfo traceChange __asm__("d_09cd9ae0");

extern "C" {
void DeleteT2K(void *scaler, int *error);
void FF_Delete_sfntClass(void *font, int *error);
void Delete_InputStream(void *stream, int *error);
void tsi_DeleteMemhandler(void *memory);
int abs(int value);
}


int CHBFontFusionProvider::lineHeight(CHBFont *font)
{
    int value = -1;
    CHBTrace trace(&traceMetrics);
    if (!font || !font->m_data) {
        trace.error(s_wrongParameters);
        return -1;
    }
    if (m_scaler) {
        FontScaler *scaler = m_scaler;
        int descent = scaler->m_descent;
        int gap = scaler->m_lineGap;
        descent = abs(descent);
        value = (short)((scaler->m_ascent + gap * 2 + descent + 0x8000) >> 16);
    } else
        trace.error(s_noScaler);
    return value;
}

int CHBFontFusionProvider::ascent(CHBFont *font)
{
    int value = -1;
    CHBTrace trace(&traceMetrics);
    if (!font || !font->m_data) {
        trace.error(s_wrongParameters);
        return -1;
    }
    if (m_scaler)
        value = (short)((m_scaler->m_ascent + m_scaler->m_lineGap + 0x8000) >> 16);
    else
        trace.error(s_noScaler);
    return value;
}

int CHBFontFusionProvider::descent(CHBFont *font)
{
    int value = -1;
    CHBTrace trace(&traceMetrics);
    if (!font || !font->m_data) {
        trace.error(s_wrongParameters);
        return -1;
    }
    if (m_scaler) {
        int descent = m_scaler->m_descent;
        value = descent < 0 ? -descent : descent;
        value = (short)((value + m_scaler->m_lineGap + 0x8000) >> 16);
    } else
        trace.error(s_noScaler);
    return value;
}

int CHBFontFusionProvider::maximumWidth(CHBFont *font)
{
    int value = -1;
    CHBTrace trace(&traceMetrics);
    if (!font || !font->m_data) {
        trace.error(s_wrongParameters);
        return -1;
    }
    if (m_scaler)
        value = (short)((m_scaler->m_maximumAdvance + 0x8000) >> 16);
    else
        trace.error(s_noScaler);
    return value;
}

int CHBFontFusionProvider::changeFont(CHBFont *font)
{
    int changed = 0;
    CHBTrace trace(&traceChange);
    if (font) {
        int id = font->m_data->m_id;
        int index = m_ids.indexOf(id);
        if (index != -1) {
            if (m_scalers[index]) {
                m_scaler = (FontScaler *)m_scalers[index];
                changed = 1;
            } else
                trace.error(s_invalidScaler);
        } else {
            trace.error(s_wrongFont);
            return 0;
        }
    }
    return changed;
}

CHBFontFusionProvider::~CHBFontFusionProvider()
{
    int error = 0;
    while (m_scalers.count() > 0) {
        void *scaler = m_scalers.first();
        if (scaler)
            DeleteT2K(scaler, &error);
        m_scalers.removeFirst();
    }
    while (m_fontClasses.count()) {
        void *font = m_fontClasses.first();
        if (font)
            FF_Delete_sfntClass(font, &error);
        m_fontClasses.removeFirst();
    }
    while (m_streams.count()) {
        void *stream = m_streams.first();
        if (stream)
            Delete_InputStream(stream, &error);
        m_streams.removeFirst();
    }
    while (m_memoryHandlers.count()) {
        void *memory = m_memoryHandlers.first();
        if (memory)
            tsi_DeleteMemhandler(memory);
        m_memoryHandlers.removeFirst();
    }
}
