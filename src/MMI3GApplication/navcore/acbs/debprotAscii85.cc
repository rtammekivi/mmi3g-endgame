/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _ZN14CDebprotOutputC1EPK8SDebprot=0x08e83614 _ZN14CDebprotOutputD1Ev=0x08e83698 memcpy=0x08049910 memset=0x0804b7cc strlen=0x0804cc08 strncpy=0x0804b1ac __movstr_i4_even=0x0804d19c */
#include "debprot.h"

extern const char g_file[] __asm__("s_09874ed0");
extern const char g_nameFormat[] __asm__("s_09874f28");
extern const char g_textFormat[] __asm__("s_09874f2c");
extern const char g_lineEnd[] __asm__("s_09874f30");

void printDebprotAscii85(const SDebprot *config, const char *name, const unsigned char *data, int size)
    __asm__("FUN_08e82e0c");
void encodeAscii85(char *text, unsigned textSize, const void *data, unsigned size) __asm__("FUN_08e83fb4");

void printDebprotAscii85(const SDebprot *config, const char *name, const unsigned char *data, int size)
{
    char text[128];
    if (size < 0)
        reportAssertion(0, g_file, 58);
    if (beginDebprotLine(config)) {
        if (name)
            printDebprot(config, g_nameFormat, name);
        while (size > 0) {
            int partSize = size > 124 ? 124 : size;
            encodeAscii85(text, sizeof(text), data, partSize);
            data += partSize;
            size -= partSize;
            if (*text)
                printDebprot(config, g_textFormat, text);
        }
        printDebprot(config, g_lineEnd);
    }
}
