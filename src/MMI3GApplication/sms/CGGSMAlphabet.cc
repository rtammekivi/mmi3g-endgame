/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

extern const char *const gsmTexts[] __asm__("d_09a5c6c0");
extern const char *const gsmEscapedTexts[] __asm__("d_09a5c4c0");

class CGGSMAlphabet {
public:
    CHBString decode(unsigned code) __asm__("FUN_08f7ab78");

private:
    int m_0;
    const char *const *m_texts;
};

CHBString CGGSMAlphabet::decode(unsigned code)
{
    CHBString text;
    if (m_texts[code] == 0) {
        m_texts = gsmEscapedTexts;
    } else {
        text = CHBString(m_texts[code]);
        m_texts = gsmTexts;
    }
    return text;
}
