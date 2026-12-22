/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _Znwj=0x0807e738 _Znaj=0x0807e760 _ZN11CScreenRectC1Ev=0x080bbd60 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN13CGLetterBlockC1Ev=0x08cfac48 _ZN12CGLetterPageD1Ev=0x08cfa800 _ZN12CGLetterPageC1Ev=0x08cfa2a8 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGLetterImageCreator.h"

void *operator new(unsigned size) throw();
void *operator new[](unsigned size) throw();

struct CGMutex;

extern "C" {
int pthread_mutex_lock(CGMutex *mutex);
int pthread_mutex_unlock(CGMutex *mutex);
}

class CGLetterDrawContext {
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual int pixelFormat() = 0;
    virtual void v27() = 0;
    virtual CGLetterImage *createImage(int width, int height, int block, CGLetterPage *page) = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void drawImage(CGLetterImage *image, const CGColor &color, const CScreenPoint &position, float angle, const CScreenPoint &center = CScreenPoint(0, 0), const CGColor &background = CGColor(0), int left = 0, int top = 0, int width = 0, int height = 0, const CScreenPoint &offset = CScreenPoint(0, 0)) = 0;
};

class CGLetterDevice {
public:
    int pixelFormat() __asm__("FUN_08d0ddd4");
    CGLetterImage *createImage(int width, int height, int block, CGLetterPage *page) __asm__("FUN_08d07f90");
    void setClip(const CScreenSize &screen, const CScreenRect *clip) __asm__("FUN_08d09500");
    void clearClip(const CScreenSize &screen) __asm__("FUN_08d09680");
    void drawImage(const CScreenSize &screen, CGLetterImage *image, const CScreenRect &target, const CScreenRect &source, const CGColor &color, int isBlended) __asm__("FUN_08d09450");
};

extern CGMutex letterMutex __asm__("d_09d0b71c");

void setLetterFormat(int format) __asm__("FUN_08cfa22c");

CGLetterImage *CGLetterPage::getImage(unsigned code, CScreenRect &rect, CGLetterDrawContext *context, CGLetterDevice *device)
{
    CGLetterImage *result = 0;
    if (m_font) {
        int block = code / CGLetterBlock::LetterAmount;
        if (block < BlockAmount) {
            if (!m_blocks[block])
                m_blocks[block] = new CGLetterBlock;
            if (m_blocks[block]) {
                if (!m_blocks[block]->m_image) {
                    UInt16 first = block * CGLetterBlock::LetterAmount;
                    CGPRFGlyph glyph;
                    UInt16 i = 0;
                    int height = 0;
                    int x = letterGap;
                    for (; i < CGLetterBlock::LetterAmount; i++) {
                        m_font->createGlyph(static_cast<UInt16>(first + i), glyph, m_angle, 1, 0, 0);
                        m_blocks[block]->m_rects[i].setPosition(CScreenPoint(x, letterGap));
                        m_blocks[block]->m_rects[i].setWidth(glyph.width());
                        m_blocks[block]->m_rects[i].setHeight(glyph.height());
                        x += glyph.width() + letterGap;
                        if (glyph.height() > height)
                            height = glyph.height();
                    }
                    height += letterGap * 2;
                    if (int hasSize = x > 0 && height > 0) {
                        if (context)
                            m_blocks[block]->m_image = context->createImage(x, height, block, this);
                        if (device)
                            m_blocks[block]->m_image = device->createImage(x, height, block, this);
                    }
                }
                if (m_blocks[block]->m_image) {
                    result = m_blocks[block]->m_image;
                    rect = m_blocks[block]->m_rects[code & (CGLetterBlock::LetterAmount - 1)];
                }
            }
        }
    }
    return result;
}

CGLetterImage *CGLetterImageCache::getImage(const CGPRFont *const font, unsigned code, UInt16 angle, CScreenRect &rect, CGLetterDrawContext *const context)
{
    CGLetterImage *result = 0;
    unsigned id = font->id();
    if (id < FontAmount) {
        if (!m_fonts[id].m_pages) {
            UInt8 amount = font->rotationAmount() * 4;
            if (amount) {
                m_fonts[id].m_amount = amount;
                m_fonts[id].m_pages = new CGLetterPage[amount];
                for (int i = amount - 1; i >= 0; i--) {
                    m_fonts[id].m_pages[i].m_font = font;
                    m_fonts[id].m_pages[i].m_angle = i * font->rotationStep();
                    m_fonts[id].m_pages[i].m_rotation = m_fonts[id].m_pages[i].m_angle / CGPRFont::QuarterCircle;
                }
            }
        }
        if (m_fonts[id].m_pages) {
            UInt8 quadrant = 0;
            int rotation = font->getRotation(angle, quadrant);
            int index = quadrant * font->rotationAmount() + rotation;
            if (index < m_fonts[id].m_amount)
                result = m_fonts[id].m_pages[index].getImage(code, rect, context, 0);
        }
    }
    return result;
}

CGLetterImage *CGLetterImageCache::getImage(const CGPRFont *const font, unsigned code, UInt16 angle, CScreenRect &rect, CGLetterDevice *const device)
{
    CGLetterImage *result = 0;
    unsigned id = font->id();
    if (id < FontAmount) {
        if (!m_fonts[id].m_pages) {
            UInt8 amount = font->rotationAmount() * 4;
            if (amount) {
                m_fonts[id].m_amount = amount;
                m_fonts[id].m_pages = new CGLetterPage[amount];
                for (int i = amount - 1; i >= 0; i--) {
                    m_fonts[id].m_pages[i].m_font = font;
                    m_fonts[id].m_pages[i].m_angle = i * font->rotationStep();
                    m_fonts[id].m_pages[i].m_rotation = m_fonts[id].m_pages[i].m_angle / CGPRFont::QuarterCircle;
                }
            }
        }
        if (m_fonts[id].m_pages) {
            UInt8 quadrant = 0;
            int rotation = font->getRotation(angle, quadrant);
            int index = quadrant * font->rotationAmount() + rotation;
            if (index < m_fonts[id].m_amount)
                result = m_fonts[id].m_pages[index].getImage(code, rect, 0, device);
        }
    }
    return result;
}

bool CGLetterImageCache::drawLetter(unsigned code, const CGPRFont *font, UInt16 angle, const CScreenPoint &position, CGLetterDevice *const device, const CScreenSize &screen, const CGColor &color, const CScreenRect *clip)
{
    bool result = false;
    setLetterFormat(device->pixelFormat());
    pthread_mutex_lock(&letterMutex);
    CScreenRect rect(CScreenPoint(0, 0), CScreenSize(10, 10));
    CGLetterImage *image = getImage(font, code, angle, rect, device);
    const CScreenSize &size = rect.m_size;
    if (image && size.m_width && size.m_height) {
        if (clip)
            device->setClip(screen, clip);
        CScreenRect target(position, rect.m_size);
        device->drawImage(screen, image, target, rect, color, 1);
        if (clip)
            device->clearClip(screen);
        result = true;
    }
    pthread_mutex_unlock(&letterMutex);
    return result;
}
