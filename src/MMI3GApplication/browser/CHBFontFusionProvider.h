#ifndef CHBFONTFUSIONPROVIDER_H
#define CHBFONTFUSIONPROVIDER_H

#pragma interface

#include "CHBFontManager.h"

struct FontScaler {
    int m_0[27];
    int m_ascent;
    int m_112;
    int m_descent;
    int m_120;
    int m_lineGap;
    int m_maximumAdvance;
};

class CFontPointerList : public CFontListBase {
public:
    void *&operator[](int index) __asm__("FUN_0805f3e4");
    void *&first() __asm__("FUN_0805f418");
    void append(void *const &pointer) __asm__("FUN_0805f580");
    void add(void *pointer) { append(pointer); }
};

class CHBFontFusionProvider : public CHBFontProvider {
public:
    CHBFontFusionProvider();
    virtual ~CHBFontFusionProvider();
    virtual int start(CHBFontManager *manager) __asm__("FUN_083bf920");
    virtual void stop() __asm__("FUN_083bf9a8");
    virtual int createFont(CHBString fileName, CHBFont *font) __asm__("FUN_083c0a68");
    virtual int deleteFont(CHBFont *font) __asm__("FUN_083c0818");
    virtual int changeFont(CHBFont *font) __asm__("FUN_083c0500");
    virtual int measureText(CHBString text, CHBFont *font) __asm__("FUN_083c027c");
    virtual int drawText(CHBString text, CHBFont *font, int x, int y, int color, int kerning)
        __asm__("FUN_083bfd54");
    virtual int lineHeight(CHBFont *font) __asm__("FUN_083bfa08");
    virtual int ascent(CHBFont *font) __asm__("FUN_083bfaa8");
    virtual int descent(CHBFont *font) __asm__("FUN_083bfb34");
    virtual int maximumWidth(CHBFont *font) __asm__("FUN_083bfbcc");

private:
    CFontStringList m_fileNames;
    CFontNumberList m_references;
    int m_error;
    FontScaler *m_scaler;
    void *m_cache;
    CFontPointerList m_scalers;
    CFontPointerList m_fontClasses;
    CFontPointerList m_streams;
    CFontPointerList m_memoryHandlers;
    CFontNumberList m_ids;
    int m_132;
};

#endif
