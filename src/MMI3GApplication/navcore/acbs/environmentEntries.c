/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
extern const char g_unsignedFormat[] __asm__("s_098742a0");
extern const char g_signedFormat[] __asm__("s_098742ac");
extern const char g_textFormat[] __asm__("s_098742b8");
extern const char g_true[] __asm__("s_098742c4");
extern const char g_false[] __asm__("s_098742cc");

int formatText(char *text, unsigned size, const char *format, ...) __asm__("FUN_08e85840");

char *addUnsignedEntry(char *text, unsigned size, const char *name, const char *rest, unsigned long value)
    __asm__("FUN_08e81710");
char *addSignedEntry(char *text, unsigned size, const char *name, const char *rest, long value) __asm__("FUN_08e81750");
char *addTextEntry(char *text, unsigned size, const char *name, const char *rest, const char *value) __asm__("FUN_08e81790");
char *addFlagEntry(char *text, unsigned size, const char *name, const char *rest, int value) __asm__("FUN_08e817d0");

char *addUnsignedEntry(char *text, unsigned size, const char *name, const char *rest, unsigned long value)
{
    formatText(text, size, g_unsignedFormat, name, 0, value, 0, rest);
    return *text ? text : 0;
}

char *addSignedEntry(char *text, unsigned size, const char *name, const char *rest, long value)
{
    formatText(text, size, g_signedFormat, name, 0, value, 0, rest);
    return *text ? text : 0;
}

char *addTextEntry(char *text, unsigned size, const char *name, const char *rest, const char *value)
{
    formatText(text, size, g_textFormat, name, 0, value, 0, rest);
    return *text ? text : 0;
}

char *addFlagEntry(char *text, unsigned size, const char *name, const char *rest, int value)
{
    return addTextEntry(text, size, name, rest, value ? g_true : g_false);
}
