/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
int textLength(const char *text) __asm__("FUN_0804cc08");
int formatText(char *to, const char *format, ...) __asm__("FUN_0804bf58");
char *joinTexts(const char *separator, int count, const char **texts, void *(*allocate)(int size)) __asm__("FUN_085ca8bc");

extern const char sText[] __asm__("s_0958a96c");
extern const char sJoined[] __asm__("s_0958a970");

char *joinTexts(const char *separator, int count, const char **texts, void *(*allocate)(int size))
{
    int i;
    int size = 0;
    if (separator == 0)
        return 0;
    int separatorLength = textLength(separator);
    for (i = 0; i < count; i++) {
        const char *text = texts[i];
        if (text) {
            int length = textLength(text);
            size += length;
            if (length > 0)
                size += separatorLength;
        }
    }
    if (size > separatorLength)
        size -= separatorLength;
    char *result = (char *)allocate(size + 1);
    if (result) {
        *result = 0;
        for (i = 0; i < count; i++) {
            const char *text = texts[i];
            if (text) {
                if (textLength(result) == 0)
                    formatText(result, sText, text);
                else if (textLength(text) != 0)
                    formatText(result, sJoined, result, separator, text);
            }
        }
    }
    return result;
}
