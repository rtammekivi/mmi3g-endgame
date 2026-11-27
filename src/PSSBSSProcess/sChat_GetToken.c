/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ChatScript {
    void *owner;
    char *pos;
};

extern const char chat_blanks[] __asm__("s_083537a4");
extern const char chat_quote[] __asm__("d_083537a9+3");

char *sChat_NextChar(struct ChatScript *c) __asm__("FUN_08165788");
int sChat_IsDelim(char ch, const char *set) __asm__("FUN_081657a4");
char *sChat_GetToken(struct ChatScript *c) __asm__("FUN_081657c8");

char *sChat_NextChar(struct ChatScript *c)
{
    char *p = c->pos;

    if (*p != 0)
        c->pos = p + 1;
    return p;
}

int sChat_IsDelim(char ch, const char *set)
{
    while (*set != 0) {
        if (*set == ch)
            return 1;
        set++;
    }
    return 0;
}

char *sChat_GetToken(struct ChatScript *c)
{
    const char *delim = chat_blanks;
    char *p;
    char *start;
    char ch;

    do {
        p = sChat_NextChar(c);
        ch = *p;
    } while (sChat_IsDelim(ch, delim));
    if (ch == 0)
        return 0;
    if (ch == '\'') {
        delim = chat_quote;
        p = sChat_NextChar(c);
    }
    start = p;
    ch = *p;
    while (ch != 0 && !sChat_IsDelim(ch, delim)) {
        p = sChat_NextChar(c);
        ch = *p;
    }
    *p = 0;
    return start;
}
