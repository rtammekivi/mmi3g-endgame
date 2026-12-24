#ifndef CGGRLINESTYLE_H
#define CGGRLINESTYLE_H

#pragma interface

#include "CGGRDrawContext.h"
#include "CGGRTextureImage.h"
#include "CGMapLineStyles.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct SGGRLevelRange {
    SGGRLevelRange();

    int m_minimum;
    int m_maximum;
};

struct SGGRLineTexture {
    int m_id;
    int m_length;
    int m_kind;
};

struct SGGRLineBits {
    unsigned m_bits;
    signed char m_first;
    signed char m_4[3];
    unsigned char m_colors[4];
};

class CGGRLinePattern {
public:
    int isEnabled() const __asm__("FUN_093367b8");

private:
    int m_0[8];
};

class CGGRLineStyle : public SGMapLineStyles {
public:
    enum { LineCount = 3 };

    CGGRLineStyle();
    ~CGGRLineStyle();
    int borderWidth(int line) const __asm__("FUN_092d1d6c");
    int lineOf(int pass) const __asm__("FUN_092d1da8");
    const SGMapLineEnd *end(int line) const __asm__("FUN_092d1dcc");
    int textureKind(int line) const __asm__("FUN_092d1e08");
    void applyEnd(const SGMapLineEnd *end, const SGMapLineStyle &style, SGGRDrawContext *context) const __asm__("FUN_092d1e30");
    void beginEnd(const SGMapLineEnd *end, const SGMapLineStyle &style, SGGRDrawContext *context) const __asm__("FUN_092d24cc");
    void begin(SGGRDrawContext *context) __asm__("FUN_092d270c");
    void apply(SGGRDrawContext *context) const __asm__("FUN_092d1e74");
    int isBlended(const SGGRDrawContext *context) const __asm__("FUN_092d1fcc");
    void end(int isTextured, SGGRDrawContext *context) const __asm__("FUN_092d2040");
    void finish(SGGRDrawContext *context) const __asm__("FUN_092d20c4");
    int largestBorderWidth() const __asm__("FUN_092d212c");
    int isEnabled(unsigned part) const __asm__("FUN_092d2154");
    void setStyles(const SGMapLineStyles &styles) __asm__("FUN_092d2888");
    void updateLine(int line, SGMapLineStyle &style, const SGMapLineStyle &previous) __asm__("FUN_092d1cd0");
    void loadBits(int line) __asm__("FUN_092d21bc");
    void loadTexture(SGGRDrawContext *, int line) __asm__("FUN_092d2284");
    void prepareTexture(SGGRDrawContext *context, int line) __asm__("FUN_092d22fc");
    const SGMapLineStyle &line(int line) const __asm__("FUN_09336780");

    const SGMapLineStyles &styles() const __asm__("FUN_092d1cc0");

private:
    CGGRTextureImage *m_textures[LineCount];
    int m_isLoaded[LineCount];
    int m_ids[5];
    SGGRLevelRange m_levels;
};

#endif
