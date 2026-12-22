/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: strlen=0x0804cc08 strcpy=0x08048cd0 */

extern "C" unsigned int strlen(const char *s);
extern "C" char *strcpy(char *to, const char *from);

void assertFailed(int code, const char *file, int line) __asm__("FUN_08e8ba78");
extern const char s_TStaticString[] __asm__("s_0945baa4");

class CRGTextString {
public:
    CRGTextString *assign(const char *text) __asm__("FUN_0828a690");

    char m_text[32];
};

CRGTextString *CRGTextString::assign(const char *text)
{
    if (strlen(text) > 31)
        assertFailed(0, s_TStaticString, 464);
    if (strlen(text) <= 31)
        strcpy(m_text, text);
    return this;
}
