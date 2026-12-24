/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: strcmp=0x0804bcd4 strlen=0x0804cc08 */
extern "C" unsigned strlen(const char *text);

enum ParameterMode {
    PARAMETER_REQUIRED,
    PARAMETER_REPEATED,
    PARAMETER_OPTIONAL
};

extern const char g_commandError[] __asm__("d_09a5b6a4");
extern const char g_lineCommand[] __asm__("s_09a1dffc");
extern const char g_lineAnswer[] __asm__("s_09a1e004");
extern const char g_keyCommand[] __asm__("s_09a1e020");
extern const char g_keyAnswer[] __asm__("s_09a1e028");
extern const char g_unknownCommand[] __asm__("s_09a1e044");

void warnCommand(const void *config, const char *format, ...) __asm__("FUN_08e832b0");
void printCommand(const char *format, ...) __asm__("FUN_08e830f0");
int compareCommand(const char *text, const char *command) __asm__("FUN_08e85694");
const char *enterText(const char *text, char key) __asm__("FUN_08e8542c");
char *getParameter(char *text, int mode, char **parameter) __asm__("FUN_09388608");

static inline int isLineEnd(int character)
{
    return character == '\r' || character == '\n';
}

int runKeyCommand(char *text) __asm__("FUN_093887b0");

int runKeyCommand(char *text)
{
    char *command;
    char *key;
    text = getParameter(text, PARAMETER_OPTIONAL, &command);
    if (!text)
        return -1;
    if (!command)
        return -(getParameter(text, PARAMETER_REQUIRED, 0) == 0);
    if (compareCommand(command, g_lineCommand) == 0) {
        int length = strlen(text);
        while (length > 0 && isLineEnd(text[length - 1])) {
            length--;
            text[length] = 0;
        }
        printCommand(g_lineAnswer, text, enterText(text, 0));
        return 0;
    }
    if (compareCommand(command, g_keyCommand) == 0) {
        text = getParameter(text, PARAMETER_REQUIRED, &key);
        text = getParameter(text, PARAMETER_REQUIRED, 0);
        if (!text)
            return -1;
        const char *answer = enterText(0, *key);
        printCommand(g_keyAnswer, *key, answer);
        return 0;
    } else {
        warnCommand(g_commandError, g_unknownCommand, -1, 268, command, text);
    }
    return -1;
}
