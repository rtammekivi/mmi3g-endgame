/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN7CGColorC1Ei=0x08cf939e _ZN7CGColorC1Ej=0x08cf939e _ZN11CGPRFEngineC1Ev=0x08cfc1a0 _ZN18CGLetterImageCacheC1Ev=0x08cfa26c */
#include "CGPRFEngine.h"
#include "CGLetterImageCreator.h"

enum { MaximumGlyphs = 200 };

CScreenRect &intersectArea(CScreenRect &area, const CScreenRect &other) __asm__("FUN_08d51ac0");
void drawText(CGLetterDevice &device, const CHBString &text, const CScreenRect &clip, const CGPRFont *font, int color,
              CGPRFEngine::HorizontalAlignment horizontal, CGPRFEngine::VerticalAlignment vertical, unsigned flags,
              CScreenRect &area, const CScreenSize &size) __asm__("FUN_08d51f64");

void drawText(CGLetterDevice &device, const CHBString &text, const CScreenRect &clip, const CGPRFont *font, int color,
              CGPRFEngine::HorizontalAlignment horizontal, CGPRFEngine::VerticalAlignment vertical, unsigned flags,
              CScreenRect &area, const CScreenSize &size)
{
    area = CScreenRect(CScreenPoint(0, 0), CScreenSize(0, 0));
    if (font) {
        CGPRFGlyph glyphs[MaximumGlyphs];
        if ((unsigned)text.length() < MaximumGlyphs) {
            CGPRFEngine engine;
            engine.setFont(font);
            engine.setAlignment(horizontal, vertical);
            for (int i = engine.arrange(text, glyphs, clip, (flags & 1) << 1) - 1; i >= 0; i--) {
                getLetterCache().drawLetter(glyphs[i].m_code, font, glyphs[i].m_angle, glyphs[i].m_position, &device, size,
                                            CGColor(color), (flags >> 1) % 2 ? &clip : 0);
                area |= CScreenRect(glyphs[i].m_position, CScreenSize(glyphs[i].width(), glyphs[i].height()));
            }
            if ((flags >> 1) & 1)
                intersectArea(area, clip);
        }
    }
}
