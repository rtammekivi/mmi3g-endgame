/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 */

struct SLimTraceLevel {
    int m_0[4];
};

struct SLimTrace {
    SLimTraceLevel m_error;
    SLimTraceLevel m_16;
    SLimTraceLevel m_warning;
    SLimTraceLevel m_info;
    SLimTraceLevel m_debug;
    char m_text[256];
};

void writeTrace(SLimTraceLevel *level, const char *format, ...) __asm__("FUN_08e832b0");
int formatTrace(char *text, int size, const char *format, __builtin_va_list arguments) __asm__("FUN_08e857c8");
void navTrace(SLimTrace *trace, int level, const char *format, ...) __asm__("FUN_08f060a4");

extern const char s_text[] __asm__("s_0991d790");

void navTrace(SLimTrace *trace, int level, const char *format, ...)
{
    if (!format)
        return;
    __builtin_va_list arguments;
    __builtin_va_start(arguments, format);
    formatTrace(trace->m_text, 255, format, arguments);
    switch (level) {
    default:
        writeTrace(&trace->m_error, s_text, trace->m_text);
        break;
    case 1:
        writeTrace(&trace->m_warning, s_text, trace->m_text);
        break;
    case 2:
        writeTrace(&trace->m_info, s_text, trace->m_text);
        break;
    case 3:
        writeTrace(&trace->m_debug, s_text, trace->m_text);
        break;
    }
}
