/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _ZN18CDebprotHookStreamC1EPK8SDebprotPFvPKc17__builtin_va_listE=0x08e83544 _ZN21CDebprotPrinterStreamC1EPK8SDebprot=0x08e835a4 _ZN21CDebprotChannelStreamC1EPK8SDebprot=0x08e83bb4 _ZN14CDebprotOutputC1EPK8SDebprot=0x08e83614 _ZN14CDebprotOutputD1Ev=0x08e83698 memcpy=0x08049910 memset=0x0804b7cc strlen=0x0804cc08 strncpy=0x0804b1ac __movstr_i4_even=0x0804d19c */
#include "debprot.h"

inline void *operator new(unsigned, void *place) { return place; }

extern "C" void *memset(void *target, int value, unsigned size);

typedef void (*DebprotHook)(const char *format, DebprotArguments arguments);

class CDebprotHookStream : public CDebprotStream {
public:
    CDebprotHookStream(const SDebprot *config, DebprotHook hook);
    virtual void vprint(const char *format, DebprotArguments arguments);

    DebprotHook m_hook;
};

class CDebprotPrinterStream : public CDebprotStream {
public:
    CDebprotPrinterStream(const SDebprot *config);
    virtual void vprint(const char *format, DebprotArguments arguments);

    DebprotPrinter m_printer;
    void *m_context;
};

class CDebprotChannelStream : public CDebprotStream {
public:
    CDebprotChannelStream(const SDebprot *config);
    virtual void vprint(const char *format, DebprotArguments arguments);
};

enum ESeverity { SeverityMessage = 1, SeverityWarning, SeverityError, SeverityFatal, SeverityAssertion };
enum ETimeMode { TimeOff = -1, TimeUnset, TimeUnsetFine, TimeMilliseconds, TimeFine };

extern DebprotHook g_debprotHook __asm__("d_09a5b6b8");
extern const char g_fineTimeFormat[] __asm__("s_09874f88");
extern const char g_wholeTimeFormat[] __asm__("s_09874f90");
extern const char g_timeFormat[] __asm__("s_09874f98");
extern const char g_lineStart[] __asm__("s_09874fa0");
extern const char g_taskSeparator[] __asm__("s_09874fa4");
extern const char g_message[] __asm__("s_09874fa8");
extern const char g_warning[] __asm__("s_09874fac");
extern const char g_error[] __asm__("s_09874fb0");
extern const char g_fatal[] __asm__("s_09874fb4");
extern const char g_assertion[] __asm__("s_09874fb8");
extern const char g_prefixEnd[] __asm__("s_09874fbc");
extern const char g_lineEnd[] __asm__("s_09874fc0");

void vprintToHook(CDebprotHookStream *stream, const char *format, DebprotArguments arguments) __asm__("FUN_08e83570");
void vprintToPrinter(CDebprotPrinterStream *stream, const char *format, DebprotArguments arguments) __asm__("FUN_08e835d8");
unsigned getFineTime() __asm__("FUN_08e882d8");
long getMilliseconds() __asm__("FUN_08e882c4");
int compareNames(const char *left, const char *right) __asm__("FUN_08e85694");

void vprintToHook(CDebprotHookStream *stream, const char *format, DebprotArguments arguments)
{
    stream->m_hook(format, arguments);
}

void vprintToPrinter(CDebprotPrinterStream *stream, const char *format, DebprotArguments arguments)
{
    stream->m_printer(stream->m_context, format, arguments);
}

CDebprotOutput::CDebprotOutput(const SDebprot *config)
{
    memset(m_storage, 0, sizeof(m_storage));
    m_stream = 0;
    if (g_debprotHook)
        m_stream = new (m_storage) CDebprotHookStream(config, g_debprotHook);
    else if (config && config->m_printer)
        m_stream = new (m_storage) CDebprotPrinterStream(config);
    else
        m_stream = new (m_storage) CDebprotChannelStream(config);
}

void printToStream(CDebprotStream *stream, const char *format, ...)
{
    DebprotArguments arguments;
    __builtin_va_start(arguments, format);
    stream->vprint(format, arguments);
    __builtin_va_end(arguments);
}

int printDebprotTime(CDebprotStream *stream)
{
    if (!stream->m_config)
        return 0;
    switch (getDebprotTimeMode(stream->m_config)) {
    case TimeOff:
    case TimeUnset:
    case TimeUnsetFine:
        return 0;
    case TimeFine: {
        unsigned time = getFineTime();
        unsigned whole = time / 10;
        unsigned fraction = time % 10;
        if (fraction)
            printToStream(stream, g_fineTimeFormat, whole, fraction);
        else
            printToStream(stream, g_wholeTimeFormat, whole);
        return 1;
    }
    default:
        printToStream(stream, g_timeFormat, getMilliseconds());
        return 1;
    }
}

void printDebprotPrefix(CDebprotStream *stream)
{
    int hasPrefix = 0;
    if (stream->m_config->m_startsLine)
        stream->write(g_lineStart, 1);
    if (stream->m_config->m_name[0]) {
        hasPrefix = 1;
        stream->write(stream->m_config->m_name, -1);
        if (!stream->m_config->m_hidesTask) {
            const char *task = getTaskName();
            if (task && compareNames(task, stream->m_config->m_name)) {
                stream->write(g_taskSeparator, 1);
                stream->write(task, -1);
            }
        }
    }
    switch (stream->m_config->m_severity) {
    case SeverityMessage:
        stream->write(g_message, 2);
        hasPrefix = 1;
        break;
    case SeverityWarning:
        stream->write(g_warning, 2);
        hasPrefix = 1;
        break;
    case SeverityError:
        stream->write(g_error, 2);
        hasPrefix = 1;
        break;
    case SeverityFatal:
        stream->write(g_fatal, 2);
        hasPrefix = 1;
        break;
    case SeverityAssertion:
        stream->write(g_assertion, 2);
        hasPrefix = 1;
        break;
    }
    if (printDebprotTime(stream) || hasPrefix)
        stream->write(g_prefixEnd, 1);
}

void vprintStreamLine(CDebprotStream *stream, const char *format, DebprotArguments arguments)
{
    printDebprotPrefix(stream);
    stream->vprint(format, arguments);
    stream->write(g_lineEnd, 1);
}
