/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -DCHBSTRING_INLINE_COMPARE_ASSIGN -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN13CGNameOutlineC1Ev=0x08cfc1a0 memcpy=0x08049910 */
#pragma interface

#include "CHBString.h"

extern "C" void *memcpy(void *target, const void *source, __SIZE_TYPE__ size);

struct CScreenPoint {
    CScreenPoint(int x, int y) : m_x(x), m_y(y) {}
    ~CScreenPoint() {}

    int m_x;
    int m_y;
};

struct CScreenSize {
    CScreenSize(int width, int height) : m_width(width), m_height(height) {}
    ~CScreenSize() {}

    int m_width;
    int m_height;
};

struct CScreenRect {
    CScreenRect(const CScreenPoint &position, const CScreenSize &size);

    CScreenPoint m_position;
    CScreenSize m_size;
};

class CGMapFont;

class CGNameOutline {
public:
    CGNameOutline();
    void setFont(const CGMapFont *font) __asm__("FUN_08cfb654");
    void measure(const CHBString &text, CScreenRect *area, int flags) __asm__("FUN_08cfc1ec");

private:
    int m_0[10];
};

extern const char s_separators[] __asm__("s_098394b2");
extern const char s_hyphen[] __asm__("s_09838ff4");

inline CScreenRect emptyArea()
{
    const CScreenPoint position(0, 0);
    const CScreenSize size(0, 0);
    return CScreenRect(position, size);
}

inline CHBString concat(const CHBString &a, const CHBString &b)
{
    CHBString text(a);
    text += b;
    return text;
}

void breakLines(const CGMapFont *font, const CHBString *texts, unsigned textAmount, CHBString *lines,
                unsigned char &lineAmount, int width, int isHyphenated) __asm__("FUN_08d51b5c");

void breakLines(const CGMapFont *font, const CHBString *texts, unsigned textAmount, CHBString *lines,
                unsigned char &lineAmount, int width, int isHyphenated)
{
    const int isValid = texts && lines;
    if (!isValid)
        return;
    unsigned char textIndex = 0;
    unsigned line = 0;
    CGNameOutline outline;
    CScreenRect area = emptyArea();
    outline.setFont(font);
    CHBString text(texts[0]);
    while (textIndex < textAmount && line < lineAmount) {
        int isSplit = 0;
        if ((int)line + 1 < lineAmount) {
            outline.measure(text, &area, 0);
            if (area.m_size.m_width > width) {
                char separators[4];
                memcpy(separators, s_separators, sizeof(separators));
                for (int position = text.length() - 1; position >= 0; position--) {
                    for (int i = 3; i >= 0; i--) {
                        if (separators[i] == text.charAt(position)) {
                            CHBString part = text.left(position);
                            outline.measure(part, &area, 0);
                            if (area.m_size.m_width <= width) {
                                isSplit = 1;
                                lines[line] = part;
                                line = (unsigned char)(line + 1);
                                text = text.mid(text.length() - position - 1);
                                position = -1;
                                break;
                            }
                        }
                    }
                }
                if (isSplit)
                    continue;
                if (isHyphenated) {
                    for (unsigned length = 1; length < (unsigned)text.length(); length++) {
                        CHBString part = concat(text.left(length), s_hyphen);
                        outline.measure(part, &area, 0);
                        if (area.m_size.m_width > width) {
                            if (length > 1) {
                                length--;
                                lines[line] = concat(text.left(length), s_hyphen);
                                line = (unsigned char)(line + 1);
                                text = text.mid(text.length() - length);
                                isSplit = 1;
                                break;
                            }
                        }
                    }
                    if (isSplit)
                        continue;
                }
            }
        }
        lines[line] = text;
        textIndex++;
        line = (unsigned char)(line + 1);
        if (textIndex < textAmount)
            text = texts[textIndex];
    }
    lineAmount = line;
}
