/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavSignTextC1Ev=0x08336d40 _ZN12CNavSignTextD1Ev=0x08336d20 _ZN13CNavSignTextsC1Ev=0x08336e5c _ZN13CNavSignTextsD1Ev=0x08336e20 */
#include "CHBString.h"

class CNavSignText {
public:
    CNavSignText();
    ~CNavSignText();
    CNavSignText &operator=(const CNavSignText &other) __asm__("FUN_081646f8");
    int contains(int type) const __asm__("FUN_08336f4c");
    const CHBString &get(int type) const __asm__("FUN_08336fa8");

private:
    int m_data[7];
};

class CNavSignTexts {
public:
    CNavSignTexts();
    ~CNavSignTexts();
    void parse(const CHBString &text) __asm__("FUN_0833852c");
    int count() const __asm__("FUN_08336c18");
    const CNavSignText &at(int index) const __asm__("FUN_08336ec4");

private:
    int m_data[13];
};

class CNavSignFormatter {
public:
    CHBString format(const CHBString &name, const CHBString &signs, int type) const __asm__("FUN_0816471c");
};

extern const char s_format[] __asm__("s_09400bfc");
CHBString CNavSignFormatter::format(const CHBString &name, const CHBString &signs, int type) const
{
    CHBString result;
    CNavSignTexts texts;
    CNavSignText text;
    if (!name.isEmpty()) {
        result = name;
    } else {
        texts.parse(signs);
        for (int i = 0; i < texts.count(); i++) {
            text = texts.at(i);
            if (text.contains(type) == 1) {
                if (!result.isEmpty())
                    result.append(s_format);
                result.append(text.get(type));
            }
        }
    }
    return result;
}
