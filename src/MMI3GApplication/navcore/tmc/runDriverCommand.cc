/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-exceptions -fno-rtti */
/* asmtree-syms: strncmp=0x0804b0cc strchr=0x0804ce00 memcpy=0x08049910 */
#pragma interface

#include "tmcData.h"

#define va_start(list, last) __builtin_va_start(list, last)
#define va_end(list) __builtin_va_end(list)

typedef __builtin_va_list va_list;

enum { CHARACTER_SPACE = 8 };

typedef struct DriverCommand {
    int m_kind;
    const char *m_text;
    char *m_result;
    int m_size;
} DriverCommand;

class Driver {
public:
    virtual void reserved0();
    virtual unsigned services();
    virtual void reserved8();
    virtual void reserved12();
    virtual void reserved16();
    virtual int control(int kind, void *argument);
};

enum { DRIVER_CALL, DRIVER_SET, DRIVER_GET, DRIVER_COMMAND = 4 };

extern const unsigned char s_characterKinds[] __asm__("d_098758f5");
extern const char s_failFormat[] __asm__("s_0942eea0");
extern const char s_fail[] __asm__("s_0942eea4");
extern const char s_text[] __asm__("s_0942eeac");
extern const char s_commandTrace[] __asm__("s_0942eeb0");
extern const char s_call[] __asm__("s_0942eec8");
extern const char s_set[] __asm__("s_0942eed0");
extern const char s_get[] __asm__("s_0942eed4");
extern const char s_unknown[] __asm__("s_0942eed8");
extern const char s_failedTrace[] __asm__("s_0942eedc");
extern const char s_resultTrace[] __asm__("s_0942eefc");

unsigned driverCount(void) __asm__("FUN_082609bc");
Driver *driverAt(unsigned index) __asm__("FUN_082609d4");
int isDriverEnabled(unsigned index) __asm__("FUN_08260a00");
int compareText(const char *left, const char *right, int size) __asm__("FUN_08e85630");
int tmcFormatList(char *text, int size, const char *format, va_list arguments) __asm__("FUN_08e857c8");
extern "C" {
char *strchr(const char *text, int character);
int strncmp(const char *left, const char *right, unsigned size);
}

void tmcFailCommand(const char *command, char *result, int size, const char *format, ...) __asm__("FUN_0825f460");
int runDriverCommand(int services, const char *command, char *result, int size) __asm__("FUN_0825f584");

static __inline__ int isSpace(char character)
{
    return (s_characterKinds[(unsigned char)character] & CHARACTER_SPACE) != 0;
}
static __inline__ int isWord(char character)
{
    return (s_characterKinds[(unsigned char)character] & CHARACTER_SPACE) == 0;
}

static __inline__ void failCommand(const char *command, char *result, int size, const char *format, va_list arguments)
{
    int length = tmcFormat(result, size, s_failFormat, s_fail);
    char *end;
    result += length;
    size -= length;
    while (isSpace(*command))
        command++;
    length = tmcFormat(result, size, s_text, command);
    end = strchr(result + 1, ' ');
    if (end) {
        *end = 0;
        length = end - result;
    }
    result += length;
    size -= length;
    if (format) {
        if (size > 1) {
            *result++ = ' ';
            size--;
            *result = 0;
        }
        tmcFormatList(result, size, format, arguments);
    }
}

void tmcFailCommand(const char *command, char *result, int size, const char *format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    failCommand(command, result, size, format, arguments);
    va_end(arguments);
}

static __inline__ int sendCommand(int services, const char *command, char *result, int size)
{
    const char *text = command;
    Driver *driver;
    DriverCommand request;
    const char *argument;
    int answer;
    unsigned i;
    tmcTrace(&tmcTraceCommand, s_commandTrace, services, command);
    driver = 0;
    for (i = 0; i < driverCount(); i++) {
        if (isDriverEnabled(i)) {
            Driver *const candidate = driverAt(i);
            if (candidate && candidate->services() & services) {
                if (driver)
                    return -2;
                driver = candidate;
            }
        }
    }
    if (!driver)
        return -3;
    *result = 0;
    while (isSpace(*text))
        text++;
    argument = 0;
    if (!compareText(text, s_call, 4)) {
        request.m_kind = DRIVER_CALL;
        argument = text + 4;
    } else if (!compareText(text, s_set, 3)) {
        request.m_kind = DRIVER_SET;
        argument = text + 3;
    } else if (!compareText(text, s_get, 3)) {
        request.m_kind = DRIVER_GET;
        argument = text + 3;
    }
    if (argument) {
        if (isWord(*argument))
            return -4;
    } else {
        return -5;
    }
    while (isSpace(*argument))
        argument++;
    request.m_text = argument;
    request.m_result = result;
    request.m_size = size;
    answer = driver->control(DRIVER_COMMAND, &request);
    if (answer < 0)
        return answer - 10;
    return answer;
}

int runDriverCommand(int services, const char *command, char *result, int size)
{
    const int status = sendCommand(services, command, result, size);
    if (status < 0) {
        if (strncmp(result, s_fail, 4)) {
            const char *name = command;
            while (*name && isWord(*name))
                name++;
            while (isSpace(*name))
                name++;
            tmcFailCommand(name, result, size, s_unknown);
        }
    }
    if (status < 0)
        tmcTrace(&tmcTraceError, s_failedTrace, services, command, result, status);
    else
        tmcTrace(&tmcTraceInfo, s_resultTrace, services, result);
    return status;
}
