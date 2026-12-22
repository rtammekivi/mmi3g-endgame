/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN13CGNameOutlineC1Ev=0x08cfc1a0 sprintf=0x0804bf58 memset=0x0804b7cc */
#include "CGMapJVRenderer.h"
#include "CHBTrace.h"

extern "C" int sprintf(char *text, const char *format, ...);
extern "C" void *memset(void *data, int value, unsigned size);

extern const CHBTraceInfo traceGetSign __asm__("d_09d0f2fc");
extern const char s_noKey[] __asm__("s_09839948");
extern const char s_countKey[] __asm__("s_09839984");
extern const char s_defaultKey[] __asm__("s_0983998c");
extern const char s_default[] __asm__("s_09839990");
extern const char s_addSignCharacter[] __asm__("s_098399b4");
extern const char s_index[] __asm__("s_098399c8");
extern const char s_sign[] __asm__("s_098399d4");

class CGNameFont;

class CGNameOutline {
public:
    CGNameOutline();
    void setFont(CGNameFont *font) __asm__("FUN_08cfb654");
    void measure(const CHBString &text, CScreenRect *area, int alignment) __asm__("FUN_08cfc1ec");

private:
    int m_0[10];
};

class CGNameFonts {
public:
    CGNameFont *const &operator[](int index) const __asm__("FUN_08d045fc");

private:
    int m_0[5];
};

struct CGMapSignStyle {
    const char *m_image;
    int m_4[4];
    int m_width;
    int m_18;
    int m_font;
    int m_20[2];
};

class CGMapSignTable {
public:
    unsigned find(const CGMapStyleKey &key, const unsigned **data) const __asm__("FUN_08d1cb7e");
    unsigned findStyles(const CGMapStyleKey &key, const CGMapSignStyle **styles) const __asm__("FUN_08d1d018");
private:
    int m_0[2];
};

void addSignCharacter(CHBString &text, int character) __asm__("FUN_08d553c8");

class CGMapRGSStyleDB {
public:
    int findFittingSign(const CHBString &text, const CGMapSignStyle *styles, unsigned amount) const __asm__("FUN_08d55490");
    const CGMapSignStyle *getSign(const CHBString &text, const CGImage **image, int character, const char *name, void *context,
                                  unsigned &flags) __asm__("FUN_08d55570");

private:
    enum { KEY_SIZE = 40, NAME_PART = 4, TEXT_INCLUDES_CHARACTER = 1 };

    int m_0;
    CGMapStyleProvider *m_provider;
    CGMapSignTable m_table;
    CGMapStyleKey m_key;
    int m_1c[11];
    CGNameFonts m_fonts;
};

int CGMapRGSStyleDB::findFittingSign(const CHBString &text, const CGMapSignStyle *styles, unsigned amount) const
{
    int result = -1;
    if (styles && text.length()) {
        unsigned i = 0;
        int fontIndex = -1;
        CScreenRect area(CScreenPoint(0, 0), CScreenSize(0, 0));
        CGNameFont *font = 0;
        CGNameOutline outline;
        for (; i < amount && styles[i].m_image; i++) {
            if (styles[i].m_font != fontIndex) {
                fontIndex = styles[i].m_font;
                font = m_fonts[fontIndex];
                if (font) {
                    outline.setFont(font);
                    outline.measure(text, &area, 0);
                }
            }
            if (font && area.m_size.m_width <= styles[i].m_width) {
                result = i;
                break;
            }
        }
    }
    return result;
}

const CGMapSignStyle *CGMapRGSStyleDB::getSign(const CHBString &text, const CGImage **image, int character, const char *name,
                                               void *context, unsigned &flags)
{
    CHBTrace trace(&traceGetSign);
    const CGMapSignStyle *style = 0;
    flags = TEXT_INCLUDES_CHARACTER;
    if (name) {
        char key[KEY_SIZE];
        key[0] = s_noKey[0];
        memset(key + 1, 0, sizeof(key) - 1);
        unsigned amount = 0;
        const unsigned *data;
        sprintf(key, s_countKey, name, character);
        m_key.set(key, NAME_PART);
        const unsigned size = m_table.find(m_key, &data);
        if (size && data) {
            const unsigned bytes = size * 4 - 4;
            const unsigned count = bytes / sizeof(CGMapSignStyle);
            if (bytes == count * sizeof(CGMapSignStyle)) {
                amount = count;
                style = (const CGMapSignStyle *)(data + 1);
                flags = *data;
            }
        }
        if (!amount) {
            sprintf(key, s_defaultKey, name);
            m_key.set(key, NAME_PART);
                const unsigned size = m_table.find(m_key, &data);
            if (size && data) {
                const unsigned bytes = size * 4 - 4;
                const unsigned count = bytes / sizeof(CGMapSignStyle);
                if (bytes == count * sizeof(CGMapSignStyle)) {
                    amount = count;
                    style = (const CGMapSignStyle *)(data + 1);
                    flags = *data;
                }
            }
            trace.info(s_default);
        }
        if (!amount) {
            sprintf(key, s_countKey, name, character);
            m_key.set(key, NAME_PART);
            amount = m_table.findStyles(m_key, &style);
            if (!amount) {
                sprintf(key, s_defaultKey, name);
                m_key.set(key, NAME_PART);
                amount = m_table.findStyles(m_key, &style);
                trace.info(s_default);
            }
        }
        if (amount > 1 && style) {
            CHBString label(text);
            if (!(flags & TEXT_INCLUDES_CHARACTER)) {
                addSignCharacter(label, character);
                trace.info(s_addSignCharacter, label.c_str());
            }
            const int index = findFittingSign(label, style, amount);
            trace.info(s_index, index);
            if (index >= 0)
                style += index;
            else
                style += amount - 1;
        }
    }
    if (style)
        *image = loadStyleImage(&m_provider->m_images, style->m_image, context, &m_provider->m_path);
    trace.info(s_sign, style);
    return style;
}
