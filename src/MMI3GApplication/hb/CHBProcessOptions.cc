/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: strcmp=0x0804bcd4 strncmp=0x0804b0cc sscanf=0x0804b4d8 getenv=0x08049494 atoi=0x0804c9d8 */
extern "C" {
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, unsigned size);
int sscanf(const char *text, const char *format, ...);
const char *getenv(const char *name);
int atoi(const char *text);
}

struct CHBProcessOptions {
    int m_breakAllowed;
    unsigned m_memoryTrace;
    unsigned m_dsiTrace;
    unsigned m_cyclicBoundCheckDelay;
    unsigned m_cyclicBoundCheckPriority;
};

extern CHBProcessOptions *s_options __asm__("d_09a31844");
extern CHBProcessOptions s_optionValues __asm__("d_09a31830");
extern int g_argumentCount __asm__("d_09a61770");
extern const char **g_arguments __asm__("d_09a61090");
extern const char optionNoBreak[] __asm__("s_093d6070");
extern const char optionMemoryTrace[] __asm__("s_093d607c");
extern const char optionUnsigned[] __asm__("s_093d6088");
extern const char optionCyclicDelay[] __asm__("s_093d608c");
extern const char optionCyclicPriority[] __asm__("s_093d60a8");
extern const char optionDsiTrace[] __asm__("s_093d60c4");
extern const char variableMemoryTrace[] __asm__("s_093d60d0");
extern const char variableDsiTrace[] __asm__("s_093d60e0");
extern const char variableCyclicDelay[] __asm__("s_093d60f0");
extern const char variableCyclicPriority[] __asm__("s_093d610c");

const CHBProcessOptions *hbProcessOptions() __asm__("FUN_08081c4c");

inline int hasArgument(const char **arguments, int index)
{
    int available = index < g_argumentCount && arguments != 0;
    return available;
}

const CHBProcessOptions *hbProcessOptions()
{
    CHBProcessOptions *options = s_options;
    if (options == 0) {
        options = s_options = &s_optionValues;
        const char **arguments = g_arguments;
        options->m_breakAllowed = 1;
        options->m_memoryTrace = 1;
        options->m_dsiTrace = 0;
        for (int i = 0; hasArgument(arguments, i) && arguments[i] != 0; i++) {
            if (strcmp(arguments[i], optionNoBreak) == 0)
                options->m_breakAllowed = 0;
            else if (strncmp(arguments[i], optionMemoryTrace, 11) == 0) {
                unsigned level = 0;
                if (sscanf(arguments[i] + 11, optionUnsigned, &level) == 1 && level <= 15) {
                    if (level != 0)
                        level |= 1;
                    options->m_memoryTrace = level;
                }
            } else if (strncmp(arguments[i], optionCyclicDelay, 24) == 0) {
                unsigned delay = 0;
                if (sscanf(arguments[i] + 24, optionUnsigned, &delay) == 1 && delay > 99)
                    options->m_cyclicBoundCheckDelay = delay;
            } else if (strncmp(arguments[i], optionCyclicPriority, 27) == 0) {
                unsigned priority = 0;
                if (sscanf(arguments[i] + 27, optionUnsigned, &priority) == 1 && priority != 0 && priority <= 62)
                    options->m_cyclicBoundCheckPriority = priority;
            } else if (strncmp(arguments[i], optionDsiTrace, 11) == 0) {
                unsigned level = 0;
                if (sscanf(arguments[i] + 11, optionUnsigned, &level) == 1 && level <= 7)
                    options->m_dsiTrace = level;
            }
        }
    }
    const char *text = getenv(variableMemoryTrace);
    if (text != 0) {
        unsigned level = atoi(text);
        if (level <= 15) {
            if (level != 0)
                level |= 1;
            options->m_memoryTrace = level;
        }
    }
    text = getenv(variableDsiTrace);
    if (text != 0) {
        unsigned level = atoi(text);
        if (level <= 7)
            options->m_dsiTrace = level;
    }
    text = getenv(variableCyclicDelay);
    if (text != 0) {
        unsigned delay = atoi(text);
        if (delay > 99)
            options->m_cyclicBoundCheckDelay = delay;
    }
    text = getenv(variableCyclicPriority);
    if (text != 0) {
        unsigned priority = atoi(text);
        if (priority <= 62)
            options->m_cyclicBoundCheckPriority = priority;
    }
    return options;
}
