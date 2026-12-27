/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
#include "CGPRFEngine.h"

static inline int isBoth(int a, int b) { return a & b; }

bool CGPRFEngine::createOutlines(const CGPRFont *font, const CGPRFGlyph *glyphs, CGPRFGlyph *outlines, int count) const
{
    if (!isBoth(count > 0, glyphs != 0) || !isBoth(outlines != 0, font != 0))
        return false;
    for (count--; __builtin_expect(count >= 0, 0); count--) {
        outlines[0] = glyphs[0];
        outlines[count] = glyphs[count];
        if (!font->placeGlyph(outlines[count]))
            goto failed;
    }
    return true;
failed:
    return false;
}
