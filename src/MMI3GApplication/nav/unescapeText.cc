/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

struct CTextReplacement {
    CHBString m_from;
    CHBString m_to;
};

enum { REPLACEMENT_COUNT = 8 };

void unescapeText(const CHBString &text, CHBString &result) __asm__("FUN_085ccf6c");

extern const char sEscapedApostrophe[] __asm__("s_0958b0f0");
extern const char sApostrophe[] __asm__("s_0958b0f4");
extern const char sEscapedBackslash[] __asm__("s_0958b0f8");
extern const char sBackslash[] __asm__("s_0958b0fc");
extern const char sEscapedNewline[] __asm__("s_0958b100");
extern const char sNewline[] __asm__("s_0958b104");
extern const char sEscapedReturn[] __asm__("s_0958b108");
extern const char sReturn[] __asm__("s_0958b10c");
extern const char sEscapedAlert[] __asm__("s_0958b110");
extern const char sAlert[] __asm__("s_0958b114");
extern const char sEscapedBackspace[] __asm__("s_0958b118");
extern const char sBackspace[] __asm__("s_0958b11c");
extern const char sEscapedTab[] __asm__("s_0958b120");
extern const char sTab[] __asm__("s_0958b124");
extern const char sEscapedVerticalTab[] __asm__("s_0958b128");
extern const char sVerticalTab[] __asm__("s_0958b12c");
extern const char sEmpty[] __asm__("s_0958b130");

void unescapeText(const CHBString &text, CHBString &result)
{
    CTextReplacement replacements[REPLACEMENT_COUNT];
    replacements[0].m_from = CHBString(sEscapedApostrophe);
    replacements[0].m_to = CHBString(sApostrophe);
    replacements[1].m_from = CHBString(sEscapedBackslash);
    replacements[1].m_to = CHBString(sBackslash);
    replacements[2].m_from = CHBString(sEscapedNewline);
    replacements[2].m_to = CHBString(sNewline);
    replacements[3].m_from = CHBString(sEscapedReturn);
    replacements[3].m_to = CHBString(sReturn);
    replacements[4].m_from = CHBString(sEscapedAlert);
    replacements[4].m_to = CHBString(sAlert);
    replacements[5].m_from = CHBString(sEscapedBackspace);
    replacements[5].m_to = CHBString(sBackspace);
    replacements[6].m_from = CHBString(sEscapedTab);
    replacements[6].m_to = CHBString(sTab);
    replacements[7].m_from = CHBString(sEscapedVerticalTab);
    replacements[7].m_to = CHBString(sVerticalTab);
    result = text;
    for (unsigned char i = 0; i < REPLACEMENT_COUNT; i++) {
        CHBStringIterator it = result.begin();
        int isPending;
        while ((isPending = it != result.end() && result != CHBString(sEmpty))) {
            it = result.find(replacements[i].m_from);
            if (it != result.end())
                result.replace(it, replacements[i].m_from.length(), replacements[i].m_to);
        }
    }
}
