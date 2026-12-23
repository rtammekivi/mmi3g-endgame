/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 */
typedef __builtin_va_list va_list;

struct SLwtTrace {
    enum { TextSize = 255 };

    int m_channel[4];
    char m_text[TextSize];
};

int navPrintList(char *text, unsigned size, const char *format, va_list arguments) __asm__("FUN_08e857c8");
void traceText(SLwtTrace *trace, const char *format, ...) __asm__("FUN_08e832b0");
void lwtTrace(SLwtTrace *trace, const char *format, ...) __asm__("FUN_08f0c568");

extern const char s_text[] __asm__("s_0991e66c");

void lwtTrace(SLwtTrace *trace, const char *format, ...)
{
    if (format) {
        va_list arguments;
        __builtin_va_start(arguments, format);
        navPrintList(trace->m_text, SLwtTrace::TextSize, format, arguments);
        __builtin_va_end(arguments);
        traceText(trace, s_text, trace->m_text);
    }
}
