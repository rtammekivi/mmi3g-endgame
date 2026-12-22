/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdaPv=0x0807e79c memset=0x0804b7cc _ZN11CScreenRectC1Ev=0x080bbd60 _ZN13CGLetterBlockC1Ev=0x08cfac48 _ZN16CGLetterPageListC1Ev=0x08cfa254 _ZN18CGLetterImageCacheC1Ev=0x08cfa26c __fpscr_values=0x09a61230 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGLetterImageCreator.h"

extern "C" void *memset(void *data, int value, unsigned size);


void drawGlyph(const CGPRFGlyph &glyph, UInt8 *target, int stride, const UInt8 *begin, const UInt8 *end) __asm__("FUN_08cfa2f0");
void createLetterPixels(const CGLetterPage *page, int block, unsigned width, unsigned height, CGLetterDrawContext *context, UInt16 **words, UInt8 **pixels, int *isGray) __asm__("FUN_08cfa5c4");
void convertLetterPixels(CGLetterDrawContext *context, int format, int width, int height, UInt16 **words, UInt8 **pixels, int *isGray, int flags) __asm__("FUN_0925871c");

CGLetterImageCache::CGLetterImageCache() : m_background(0)
{
}

void createLetterPixels(const CGLetterPage *page, int block, unsigned width, unsigned height, CGLetterDrawContext *context, UInt16 **const words, UInt8 **const pixels, int *const isGray)
{
    unsigned size = width * height;
    *pixels = new UInt8[size];
    *isGray = 1;
    *words = 0;
    UInt8 *data = *pixels;
    int hasFont = page->m_font && width;
    if (hasFont) {
        int hasPixels = height && data;
        if (hasPixels) {
            if (letterGap)
                memset(data, 0, size);
            UInt16 code = block * CGLetterBlock::LetterAmount;
            int x = letterGap;
            data += x * width;
            UInt16 i = 0;
            CGPRFGlyph glyph;
            for (; i < CGLetterBlock::LetterAmount; i++) {
                page->m_font->createGlyph(static_cast<UInt16>(code + i), glyph, page->m_angle, 1, 0, 0);
                drawGlyph(glyph, data + x, width, *pixels, *pixels + width * height - 1);
                x += glyph.width() + letterGap;
            }
            if (!context) {
                UInt16 *word = new UInt16[width * height];
                *words = word;
                const char *name = page->m_font->name();
                int color = name && *name == 'w' ? 0xffff : 0;
                const UInt8 *source = *pixels;
                unsigned background = getLetterCache().m_background;
                int count = width * height;
                while (count--) {
                    *word++ = *source == 0 ? background : *source < 200 ? ~color : color;
                    source++;
                }
                delete[] *pixels;
                *pixels = 0;
                return;
            }
        }
    }
    convertLetterPixels(context, 7, width, height, words, pixels, isGray, 0);
}

CGLetterBlock::CGLetterBlock() : m_image(0)
{
}
