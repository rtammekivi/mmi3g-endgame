/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c sprintf=0x0804bf58 _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZN17CGMapStyleHandler4fontEt=0x0926ec14 _ZN7CHBListIPK9CGMapFontEixEi=0x08d045fc _ZN7CHBListIPK9CGMapFontE6insertEiiPKS2_=0x08d04a60 _ZNK20CGMapStyleProperties4fontERK14CGMapStylePathP14CGMapStyleFont=0x08d1d238 */
#include "CGMapStyleHandler.h"
#include "CHBTrace.h"

extern "C" int sprintf(char *text, const char *format, ...);

extern const char s_099fb39c[] __asm__("s_099fb39c");
extern const char s_099fb8cc[] __asm__("s_099fb8cc");

extern const CHBTraceInfo traceFont __asm__("d_09d8556c");
extern const CHBTraceInfo traceLoadFonts __asm__("d_09d85578");

const CGMapFont *createFont(const char *name, unsigned short size, int isBold, int isItalic) __asm__("FUN_08cfd888");

const CGMapFont *CGMapStyleHandler::font(unsigned short id)
{
    CHBTrace trace(&traceFont);
    int index = id;
    const CGMapFont *font = 0;
    trace.info(s_099fb39c, index);
    if (m_fonts.count() && index < m_fonts.count())
        font = m_fonts[index];
    return font;
}

void CGMapStyleHandler::loadFonts()
{
    CHBTrace trace(&traceLoadFonts);
    selectPath();
    for (unsigned i = 0; i < FontCount; i++) {
        char name[20];
        CGMapStyleFont style;
        sprintf(name, s_099fb8cc, i);
        m_path.set(name, 6);
        if (m_properties.font(m_path, &style)) {
            m_fonts.append(createFont(style.m_name, style.m_size, style.m_isBold, style.m_isItalic));
        } else {
            m_fonts.append(0);
        }
    }
}
