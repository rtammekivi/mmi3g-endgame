#ifndef NAVCORE_ACBS_DEBPROT_H
#define NAVCORE_ACBS_DEBPROT_H

typedef __builtin_va_list DebprotArguments;
typedef int (*DebprotPrinter)(void *context, const char *format, DebprotArguments arguments);

struct SDebprot {
    SDebprot(int debugClass, const char *name, char isActive, short level, char startsLine, char hidesTask, int severity,
             char showsTime);

    unsigned m_class : 5;
    unsigned m_level : 2;
    unsigned m_isActive : 1;
    unsigned m_startsLine : 1;
    unsigned m_hidesTask : 1;
    unsigned m_severity : 3;
    unsigned m_isDynamic : 1;
    unsigned m_showsTime : 1;
    unsigned m_channel : 7;
    unsigned m_threshold : 2;
    char m_name[4];
    DebprotPrinter m_printer;
    void *m_context;
};

class CDebprotStream {
public:
    CDebprotStream(const SDebprot *config);
    virtual void vprint(const char *format, DebprotArguments arguments) = 0;
    virtual void write(const char *text, int size);
    virtual void flush();
    virtual ~CDebprotStream();

    const SDebprot *m_config;
};

class CDebprotOutput {
public:
    CDebprotOutput(const SDebprot *config);
    ~CDebprotOutput();
    CDebprotStream *getStream() __asm__("FUN_08e82d30");

private:
    char m_storage[100];
    CDebprotStream *m_stream;
};

unsigned getDebprotThreshold(unsigned debugClass) __asm__("FUN_08e854cc");
void setDebprotName(SDebprot *config, const char *name) __asm__("FUN_08e83364");
void updateDebprotThreshold(const SDebprot *config) __asm__("FUN_08e83160");
int getDebprotTimeMode(const SDebprot *config) __asm__("FUN_08e82ebc");
char isDebprotEnabled(const SDebprot *config) __asm__("FUN_08e8319c");

void vprintDebprot(const SDebprot *config, const char *format, DebprotArguments arguments) __asm__("FUN_08e82f00");
void printDebprot(const SDebprot *config, const char *format, ...) __asm__("FUN_08e82f90");
void writeDebprot(const SDebprot *config, const char *text, int size) __asm__("FUN_08e83004");
void vprintAcbsLog(const char *format, DebprotArguments arguments) __asm__("FUN_08e83080");
void printAcbsLog(const char *format, ...) __asm__("FUN_08e830f0");
int beginDebprotLine(const SDebprot *config) __asm__("FUN_08e831f0");
void vprintDebprotLine(const SDebprot *config, const char *format, DebprotArguments arguments) __asm__("FUN_08e83244");
void printDebprotLine(const SDebprot *config, const char *format, ...) __asm__("FUN_08e832b0");

void printToStream(CDebprotStream *stream, const char *format, ...) __asm__("FUN_08e837c8");
int printDebprotTime(CDebprotStream *stream) __asm__("FUN_08e83840");
void printDebprotPrefix(CDebprotStream *stream) __asm__("FUN_08e838e4");
void vprintStreamLine(CDebprotStream *stream, const char *format, DebprotArguments arguments) __asm__("FUN_08e83a24");

const char *getTaskName() __asm__("FUN_08f4ba98");
void reportAssertion(int condition, const char *file, int line) __asm__("FUN_08e8ba78");

static inline char isDebprotActive(const SDebprot *config)
{
    char isActive;
    if (!config)
        isActive = 0;
    else if (!config->m_isActive)
        isActive = 0;
    else if (config->m_level > config->m_threshold)
        isActive = 0;
    else
        isActive = 1;
    return isActive;
}

#endif
