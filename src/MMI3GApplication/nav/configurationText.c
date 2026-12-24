/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: strlen=0x0804cc08 strstr=0x0804ae2c */
unsigned strlen(const char *text);
char *strstr(const char *text, const char *part);

enum { FixedAmount = 67, TextSize = 200 };

extern const char *const g_configurationTexts[] __asm__("d_09a1d998");
extern const char g_prefix[] __asm__("s_09a1d990");
extern const char g_format[] __asm__("s_09a1d980");
extern char g_configurationText[] __asm__("d_09d94c3c");

const char *getConfigurationEntry(int index) __asm__("FUN_08e817f8");
int printText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");

const char *getConfigurationText(int index, int *length) __asm__("FUN_093880ac");

const char *getConfigurationText(int index, int *length)
{
    if (length)
        *length = 0;
    if (index >= FixedAmount) {
        const char *name = getConfigurationEntry(index - FixedAmount);
        if (name) {
            const char *value = name + strlen(name) + 1;
            const char *comment = value + strlen(value) + 1;
            printText(g_configurationText, TextSize, g_format, name, value, comment);
            if (length)
                *length = strlen(g_configurationText);
            return g_configurationText;
        }
    } else if ((unsigned)index < FixedAmount) {
        const char *text = g_configurationTexts[index];
        if (!text)
            return 0;
        text = strstr(text, g_prefix);
        if (text) {
            const char *end = text;
            while (*end && *end != '!' && *end != '\n')
                end++;
            if (length)
                *length = end - text;
            return text;
        }
    }
    return 0;
}
