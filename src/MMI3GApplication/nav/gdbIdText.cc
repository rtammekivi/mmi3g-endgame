/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: sprintf=0x0804bf58 */
struct SGdbId {
    unsigned m_words[4];
};

struct SGdbKindId {
    unsigned m_words[4];
    unsigned char m_kind;
};

extern const char idFormat[] __asm__("s_0981bc8c");
extern const char kindIdFormat[] __asm__("s_0981bca0");
extern "C" int sprintf(char *text, const char *format, ...);

char *formatId(const SGdbId *id, char *text) __asm__("FUN_08ca8c50");
char *formatKindId(const SGdbKindId *id, char *text) __asm__("FUN_08ca8c88");

char *formatId(const SGdbId *id, char *text)
{
    if (!text)
        return 0;
    sprintf(text, idFormat, id->m_words[0], id->m_words[1], id->m_words[2], id->m_words[3]);
    return text;
}

char *formatKindId(const SGdbKindId *id, char *text)
{
    if (text)
        sprintf(text, kindIdFormat, id->m_kind, id->m_words[0], id->m_words[1], id->m_words[2], id->m_words[3]);
    return text;
}
