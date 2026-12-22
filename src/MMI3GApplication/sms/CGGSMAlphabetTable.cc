/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13CGsmSymbolMapC1Ev=0x08f7ad64 _ZN13CGGSMAlphabetC1Ev=0x08f7b2c0 _ZN13CGGSMAlphabetD1Ev=0x08f7ad00 _ZN13CGsmSymbolMapD1Ev=0x08f7acb4 _ZTV13CGGSMAlphabet=0x09935238 */
#pragma interface "CGGSMAlphabetTable.cc"
#define CHBSTRING_UNSIGNED_AT
#include "CHBString.h"

struct CGsmSymbol {
    unsigned short value;
    unsigned short bits;
};

class CGsmSymbolMap {
public:
    CGsmSymbolMap();
    ~CGsmSymbolMap();
    int find(const int &character) const __asm__("FUN_08f7af50");
    int insert(const int &character, const CGsmSymbol &symbol) __asm__("FUN_08f7b284");
    const CGsmSymbol &valueAt(int index) const __asm__("FUN_08f7adb4");

private:
    int m_0[7];
};

extern const char *const gsmTexts[] __asm__("d_09a5c6c0");
extern const char *const gsmEscapedTexts[] __asm__("d_09a5c4c0");

class CGGSMAlphabet {
public:
    CGGSMAlphabet();
    virtual ~CGGSMAlphabet();
    int encode(int character, int &value, int &bits) const __asm__("FUN_08f7af94");

private:
    const char *const *m_texts;
    CGsmSymbolMap m_symbols;
};

CGGSMAlphabet::CGGSMAlphabet() : m_texts(gsmTexts)
{
    CGsmSymbol symbol;
    int escape = 255;
    CHBString text;
    for (unsigned short i = 0; i < 128; i++) {
        if (gsmTexts[i] == 0) {
            escape = (unsigned char)i;
        } else {
            text = CHBString(gsmTexts[i]);
            if (text.length() != 0) {
                symbol.value = i;
                symbol.bits = 7;
                m_symbols.insert(text.at(0), symbol);
            }
        }
    }
    for (unsigned short i = 0; i < 128; i++) {
        if (gsmEscapedTexts[i] != 0) {
            text = CHBString(gsmEscapedTexts[i]);
            if (text.length() != 0) {
                symbol.value = (i << 7) | escape;
                symbol.bits = 14;
                m_symbols.insert(text.at(0), symbol);
            }
        }
    }
}

CGGSMAlphabet::~CGGSMAlphabet()
{
    m_texts = 0;
}

int CGGSMAlphabet::encode(int character, int &value, int &bits) const
{
    int found = 0;
    int index = m_symbols.find(character);
    if (index != -1) {
        CGsmSymbol symbol = m_symbols.valueAt(index);
        value = symbol.value;
        bits = symbol.bits;
        found = 1;
    }
    return found;
}
