/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1EPKcj=0x08078018 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZdaPv=0x0807e79c _Znaj=0x0807e760 gf_context_disable_clipping=0x0804afec gf_context_set_clipping=0x08049750 memcpy=0x08049910 */
#define CHBSTRING_SIZED_CTOR
#include "CHBEZWorkerThread.h"
#include "CHBFontManager.h"

extern const char s_file[] __asm__("s_094f2d90");
extern const char s_findNoManager[] __asm__("s_094f2da4");
extern const char s_foundFont[] __asm__("s_094f2dd4");
extern const char s_foundUndefined[] __asm__("s_094f2e10");
extern const char s_infoNoManager[] __asm__("s_094f2e50");
extern const char s_infoNoFont[] __asm__("s_094f2e84");
extern const char s_fontInfo[] __asm__("s_094f2eb0");
extern const char s_widthNotReady[] __asm__("s_094f2f00");
extern const char s_widthNoLength[] __asm__("s_094f2f30");
extern const char s_widthNoManager[] __asm__("s_094f2f54");
extern const char s_widthNoMemory[] __asm__("s_094f2f8c");
extern const char s_widthNoFont[] __asm__("s_094f2fd0");
extern const char s_textWidth[] __asm__("s_094f3004");
extern const char s_drawText[] __asm__("s_094f34e4");
extern const char s_drawTextNotReady[] __asm__("s_094f3534");
extern const char s_drawTextNoManager[] __asm__("s_094f3560");
extern const char s_drawTextNoMemory[] __asm__("s_094f3594");
extern const char s_drawTextNoClipping[] __asm__("s_094f35d4");
extern const char s_drawTextNoFont[] __asm__("s_094f35f8");

extern const CHBTraceInfo traceFindFont __asm__("d_09cd9b64");
extern const CHBTraceInfo traceFontInfo __asm__("d_09cd9b58");
extern const CHBTraceInfo traceTextWidth __asm__("d_09cd9b4c");
extern const CHBTraceInfo traceDrawText __asm__("d_09cd9b40");

extern "C" void *memcpy(void *target, const void *source, unsigned size);

int CHBEZPlusWave::findFont(int, const char *family, const CBrowserFontRequest *request)
{
    CHBTrace trace(&traceFindFont);
    if (!request) {
        hbAssertFailed(646, s_file);
        return -1;
    }
    if (!m_fontManager) {
        trace.warning(s_findNoManager);
        return -1;
    }
    int style = 0;
    if (request->m_italic == 1)
        style = 2;
    if (request->m_weight >= 6 && request->m_weight <= 8)
        style |= 1;
    int font = m_fontManager->createFont(family, request->m_size, style);
    if (trace.isEnabled(8)) {
        if (family)
            trace.info(s_foundFont, family, request->m_size, font);
        else
            trace.info(s_foundUndefined, request->m_size, font);
    }
    return font;
}

void CHBEZPlusWave::getFontInfo(int, int font, CBrowserFontInfo *info)
{
    CHBTrace trace(&traceFontInfo);
    if (!info) {
        hbAssertFailed(710, s_file);
        return;
    }
    if (!m_fontManager) {
        trace.warning(s_infoNoManager);
        return;
    }
    if (!m_fontManager->selectFont(font))
        trace.warning(s_infoNoFont);
    int ascent = m_fontManager->ascent();
    int descent = m_fontManager->descent();
    info->m_height = m_fontManager->lineHeight();
    info->m_ascent = ascent < 0 ? -ascent : ascent;
    info->m_descent = descent < 0 ? -descent : descent;
    info->m_minimumWidth = 1;
    info->m_maximumWidth = m_fontManager->maximumWidth();
    trace.info(s_fontInfo, info->m_height, info->m_ascent, info->m_descent, info->m_minimumWidth,
               info->m_maximumWidth);
}

int CHBEZPlusWave::getTextWidth(int context, const char *text, int length, int font)
{
    CHBTrace trace(&traceTextWidth);
    if (!m_ok && !m_context) {
        trace.warning(s_widthNotReady);
        return 0;
    }
    if (!length) {
        trace.info(s_widthNoLength);
        return 0;
    }
    if (!m_fontManager) {
        hbAssertFailed(767, s_file);
        trace.warning(s_widthNoManager);
        return 0;
    }
    char *buffer = new char[length];
    if (!buffer) {
        trace.warning(s_widthNoMemory);
        return 0;
    }
    clearMemory(buffer, 0, length);
    if (!text) {
        hbAssertFailed(784, s_file);
        delete[] buffer;
        return 0;
    }
    for (int i = 0; i < length; i++) {
        if ((unsigned char)text[i] <= 31)
            buffer[i] = ' ';
        else
            buffer[i] = text[i];
    }
    CHBString string(buffer, length);
    if (context != 1)
        hbAssertFailed(805, s_file);
    if (!m_fontManager->selectFont(font))
        trace.warning(s_widthNoFont);
    int width = m_fontManager->measureText(string);
    CHBString original(text, length);
    if (buffer)
        delete[] buffer;
    trace.info(s_textWidth, original.c_str(), width);
    return width;
}

void CHBEZPlusWave::drawText(int context, int x, int y, const char *text, int length, int color, int font,
                             const CBrowserRect *clip)
{
    CHBTrace trace(&traceDrawText);
    if (!clip) {
        hbAssertFailed(833, s_file);
        return;
    }
    char *copy = new char[length + 1];
    if (copy) {
        clearMemory(copy, 0, length + 1);
        memcpy(copy, text, length);
        trace.info(s_drawText, context, m_surface, copy, clip->x, clip->y, clip->width, clip->height, m_window);
        delete[] copy;
    }
    if (!m_ok && !m_context) {
        trace.warning(s_drawTextNotReady);
        return;
    }
    if (!m_fontManager) {
        hbAssertFailed(865, s_file);
        trace.warning(s_drawTextNoManager);
        return;
    }
    char *buffer = new char[length];
    if (!buffer) {
        trace.warning(s_drawTextNoMemory);
        return;
    }
    clearMemory(buffer, 0, length);
    if (!text) {
        hbAssertFailed(881, s_file);
    } else {
        for (int i = 0; i < length; i++) {
            if ((unsigned char)text[i] <= 31)
                buffer[i] = ' ';
            else
                buffer[i] = text[i];
        }
    }
    CHBString string(buffer, length);
    if (context != 1)
        hbAssertFailed(899, s_file);
    if (gf_context_set_clipping(m_context, clip->x + m_barWidth, clip->y, clip->x + clip->width + m_barWidth - 1,
                                clip->y + clip->height - 1))
        trace.warning(s_drawTextNoClipping);
    if (!m_fontManager->selectFont(font))
        trace.warning(s_drawTextNoFont);
    m_fontManager->drawText(string, x + m_barWidth, y, color, 1);
    gf_context_disable_clipping(m_context);
    if (buffer)
        delete[] buffer;
    *m_redraw = 1;
    notifyDraw();
}
