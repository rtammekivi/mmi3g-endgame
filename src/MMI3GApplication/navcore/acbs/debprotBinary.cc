/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _ZN14CDebprotOutputC1EPK8SDebprot=0x08e83614 _ZN14CDebprotOutputD1Ev=0x08e83698 memcpy=0x08049910 */
#include "debprot.h"

class CAscii85Encoder {
public:
    void begin(char *text, int size) __asm__("FUN_08e7d544");
    void put(int value, int bits) __asm__("FUN_08e7d578");
    const char *finish() __asm__("FUN_08e7d614");

private:
    int m_0[6];
};

enum { LineSize = 16 };

extern const char g_lineFormat[] __asm__("s_09a1e0c8");
extern const char g_end[] __asm__("s_09a1e0f8");

void printStreamData(CDebprotStream *stream, const unsigned char *data, int size) __asm__("FUN_093888e4");
void printBinaryPrefix(CDebprotStream *stream, unsigned number) __asm__("FUN_093889e0");
void vprintBinary(CDebprotStream *stream, unsigned number, const char *format, DebprotArguments arguments) __asm__("FUN_09388c5c");
void vprintDebprotBinary(const SDebprot *config, unsigned number, const char *format, DebprotArguments arguments) __asm__("FUN_09388cb4");
void vprintNumbered(const SDebprot *config, unsigned number, const char *format, DebprotArguments arguments) __asm__("FUN_09388d64");

void printStreamData(CDebprotStream *stream, const unsigned char *data, int size)
{
    while (size > 0) {
        int amount = LineSize;
        if (size < amount)
            amount = size;
        const unsigned char *start = data;
        CAscii85Encoder encoder;
        char text[20];
        encoder.begin(text, sizeof text);
        size -= amount;
        while (--amount >= 0)
            encoder.put(*data++, 8);
        const char *line = encoder.finish();
        if (line)
            printToStream(stream, g_lineFormat, 8, line, (long long)(int)start);
    }
}

void vprintBinary(CDebprotStream *stream, unsigned number, const char *format, DebprotArguments arguments)
{
    printBinaryPrefix(stream, number);
    if (format)
        stream->vprint(format, arguments);
    stream->write(g_end, 1);
}

void vprintDebprotBinary(const SDebprot *config, unsigned number, const char *format, DebprotArguments arguments)
{
    if (isDebprotEnabled(config)) {
        CDebprotOutput output(config);
        vprintBinary(output.getStream(), number, format, arguments);
    }
}

void vprintNumbered(const SDebprot *config, unsigned number, const char *format, DebprotArguments arguments)
{
    vprintDebprotBinary(config, number, format, arguments);
}
