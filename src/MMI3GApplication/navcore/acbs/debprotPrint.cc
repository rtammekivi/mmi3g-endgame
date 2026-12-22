/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _ZN14CDebprotOutputC1EPK8SDebprot=0x08e83614 _ZN14CDebprotOutputD1Ev=0x08e83698 memcpy=0x08049910 memset=0x0804b7cc strlen=0x0804cc08 strncpy=0x0804b1ac __movstr_i4_even=0x0804d19c */
#include "debprot.h"

enum { AcbsLogClass = 21 };

void vprintDebprot(const SDebprot *config, const char *format, DebprotArguments arguments)
{
    if (isDebprotActive(config)) {
        CDebprotOutput output(config);
        output.getStream()->vprint(format, arguments);
    }
}

void printDebprot(const SDebprot *config, const char *format, ...)
{
    DebprotArguments arguments;
    __builtin_va_start(arguments, format);
    vprintDebprot(config, format, arguments);
    __builtin_va_end(arguments);
}

void writeDebprot(const SDebprot *config, const char *text, int size)
{
    if (isDebprotActive(config)) {
        CDebprotOutput output(config);
        output.getStream()->write(text, size);
    }
}

void vprintAcbsLog(const char *format, DebprotArguments arguments)
{
    if (getDebprotThreshold(AcbsLogClass)) {
        CDebprotOutput output(0);
        output.getStream()->vprint(format, arguments);
    }
}

void printAcbsLog(const char *format, ...)
{
    DebprotArguments arguments;
    __builtin_va_start(arguments, format);
    vprintAcbsLog(format, arguments);
    __builtin_va_end(arguments);
}

int beginDebprotLine(const SDebprot *config)
{
    if (!isDebprotEnabled(config))
        return 0;
    CDebprotOutput output(config);
    printDebprotPrefix(output.getStream());
    return 1;
}

void vprintDebprotLine(const SDebprot *config, const char *format, DebprotArguments arguments)
{
    if (isDebprotEnabled(config)) {
        CDebprotOutput output(config);
        vprintStreamLine(output.getStream(), format, arguments);
    }
}

void printDebprotLine(const SDebprot *config, const char *format, ...)
{
    if (config) {
        DebprotArguments arguments;
        __builtin_va_start(arguments, format);
        vprintDebprotLine(config, format, arguments);
        __builtin_va_end(arguments);
    }
}
