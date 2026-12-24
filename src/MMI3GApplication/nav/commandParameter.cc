/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: strcmp=0x0804bcd4 strlen=0x0804cc08 */
extern "C" {
int strcmp(const char *left, const char *right);
unsigned strlen(const char *text);
}

enum ParameterMode {
    PARAMETER_REQUIRED,
    PARAMETER_REPEATED,
    PARAMETER_OPTIONAL
};

extern const char g_commandError[] __asm__("d_09a5b6a4");
extern const char g_tooMany[] __asm__("s_09a1dcc8");
extern const char g_tooFew[] __asm__("s_09a1dd48");
extern const char g_missingQuote[] __asm__("s_09a1ddc0");
extern const char g_missingSpace[] __asm__("s_09a1de4c");
extern const char g_isEmpty[] __asm__("s_09a1dee8");
extern const char g_missingCharacter[] __asm__("s_09a1df74");
extern char *g_lastParameter __asm__("d_09a5fa4c");

void warnCommand(const void *config, const char *format, ...) __asm__("FUN_08e832b0");
char *skipSpaces(char *text) __asm__("FUN_093885e0");

static inline int isVisible(char character)
{
    return (unsigned char)(character - 1) > 31;
}

static inline int isQuoted(int character)
{
    return character != '"' && character;
}

char *getParameter(char *text, int mode, char **parameter) __asm__("FUN_09388608");

char *getParameter(char *text, int mode, char **parameter)
{
    if (!parameter) {
        if (text && *text) {
            do {
                warnCommand(g_commandError, g_tooMany, -1, 122, text);
            } while (0);
            return 0;
        }
        return text;
    }
    *parameter = 0;
    if (!text)
        return 0;
    text = skipSpaces(text);
    if (!*text) {
        if (mode == PARAMETER_REQUIRED) {
            warnCommand(g_commandError, g_tooFew, -1, 137);
            return 0;
        } else if (mode == PARAMETER_REPEATED) {
            *parameter = g_lastParameter;
        } else if (mode == PARAMETER_OPTIONAL) {
            *parameter = 0;
        }
    } else {
        if (*text == '"') {
            text++;
            *parameter = text;
            char *target = text;
            while (isQuoted(*text)) {
                if (*text == '\\') {
                    text++;
                    if (!*text) {
                        warnCommand(g_commandError, g_missingCharacter, -1, 157);
                        return 0;
                    }
                }
                *target++ = *text++;
            }
            if (!*text) {
                warnCommand(g_commandError, g_missingQuote, -1, 165);
                return 0;
            }
            *text++ = 0;
            if (isVisible(*text)) {
                warnCommand(g_commandError, g_missingSpace, -1, 171);
                return 0;
            }
        } else {
            *parameter = text;
            char *end = text;
            while (isVisible(*end))
                end++;
            text = end;
            if (*end)
                *text++ = 0;
        }
    }
    if (mode == PARAMETER_REQUIRED && (!*parameter || !**parameter)) {
        warnCommand(g_commandError, g_isEmpty, -1, 188);
        return 0;
    }
    return skipSpaces(text);
}
