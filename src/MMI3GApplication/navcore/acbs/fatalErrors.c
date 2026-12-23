/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: strnicmp=0x0804c2bc strrchr=0x0804a550 atomic_add_value=0x0804b1c8 atomic_sub=0x0804bb68 */
enum { Repeats = 10 };

extern int g_errorLog __asm__("d_09a5b6a4");
extern unsigned g_activeAssertions __asm__("d_09a5bbb4");
extern const char g_nonfatal[] __asm__("s_09877098");
extern const char g_fatalError[] __asm__("s_098770a4");
extern const char g_warning[] __asm__("s_098770b0");
extern const char g_shutdown[] __asm__("s_098770b8");
extern const char g_shuttingDown[] __asm__("s_098770dc");
extern const char g_unknown[] __asm__("s_098770f8");
extern const char g_assertionFailed[] __asm__("s_098770fc");

int strnicmp(const char *left, const char *right, unsigned size);
char *strrchr(const char *text, int character);
unsigned atomic_add_value(unsigned *value, unsigned increment);
void atomic_sub(unsigned *value, unsigned decrement);
int lockTasks() __asm__("FUN_08e88dc8");
int unlockTasks() __asm__("FUN_08e88de0");
const char *getTaskName() __asm__("FUN_08f4ba98");
void printAcbsLog(const char *format, ...) __asm__("FUN_08e830f0");
void printDebprotLine(const void *config, const char *format, ...) __asm__("FUN_08e832b0");
void exitNavigation(const char *message) __asm__("FUN_08e896ec");
void clearSections(int number) __asm__("FUN_08e820bc");
void exitAfterFatalError() __asm__("FUN_08e8b9d0");
void failAssertion(const char *condition, const char *file, int line) __asm__("FUN_08e882a8");

void reportFatalError(const char *text) __asm__("FUN_08e8b9ec");
void reportAssertion(const char *condition, const char *file, int line) __asm__("FUN_08e8ba78");

static inline int isFatalText(const char *text)
{
    if (strnicmp(text, g_nonfatal, 8) == 0)
        return 0;
    return 1;
}

void reportFatalError(const char *text)
{
    int isFatal = isFatalText(text);
    int i;
    lockTasks();
    printAcbsLog(g_shutdown, getTaskName(), isFatal ? g_fatalError : g_warning, text);
    for (i = 0; i < Repeats; i++)
        printAcbsLog(g_shuttingDown);
    exitNavigation(text);
    clearSections(0);
    exitAfterFatalError();
    for (;;)
        ;
}

void reportAssertion(const char *condition, const char *file, int line)
{
    if (atomic_add_value(&g_activeAssertions, 1) == 0) {
        const char *text = condition ? condition : g_unknown;
        unsigned i;
        if (!file) {
            file = g_unknown;
        } else {
            const char *separator = strrchr(file, '\\');
            if (separator)
                file = separator + 1;
            separator = strrchr(file, '/');
            if (separator)
                file = separator + 1;
        }
        lockTasks();
        for (i = 0; i < Repeats; i++)
            printDebprotLine(&g_errorLog, g_assertionFailed, file, line, text);
        unlockTasks();
        failAssertion(condition, file, line);
    }
    atomic_sub(&g_activeAssertions, 1);
}
