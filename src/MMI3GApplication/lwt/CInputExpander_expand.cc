/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: strlen=0x0804cc08 strcpy=0x08048cd0 */
extern "C" unsigned strlen(const char *text);
extern "C" char *strcpy(char *target, const char *source);

struct SAbbreviationWord;

class CInputExpander {
public:
    unsigned expand(const char *text) __asm__("FUN_093855e0");

private:
    enum { TextAmount = 8, TextSize = 128 };

    unsigned expandWords(const char *text) __asm__("FUN_093851a0");

    int m_isDisabled;
    SAbbreviationWord *m_words;
    int m_wordAmount;
    char m_texts[TextAmount][TextSize];
    unsigned m_textAmount;
};

unsigned CInputExpander::expand(const char *text)
{
    unsigned result = 0;
    if (!m_isDisabled) {
        if (m_wordAmount && m_words)
            result = expandWords(text);
    } else {
        m_textAmount = 0;
        unsigned length = strlen(text);
        m_texts[0][0] = 0;
        if (length < TextSize) {
            strcpy(m_texts[0], text);
            m_textAmount = 1;
            result = 1;
        }
    }
    return result;
}
