/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _ZN14CDebprotOutputC1EPK8SDebprot=0x08e83614 _ZN14CDebprotOutputD1Ev=0x08e83698 memcpy=0x08049910 memset=0x0804b7cc strlen=0x0804cc08 strncpy=0x0804b1ac __movstr_i4_even=0x0804d19c */
#include "debprot.h"

extern const char g_file[] __asm__("s_09874e70");
extern const char g_byteFormat[] __asm__("s_09874ec4");
extern const char g_lineEnd[] __asm__("s_09874ecc");

void printDebprotHex(const SDebprot *config, const char *name, const unsigned char *data, int size) __asm__("FUN_08e82d44");

void printDebprotHex(const SDebprot *config, const char *name, const unsigned char *data, int size)
{
    if (size < 0)
        reportAssertion(0, g_file, 54);
    if (isDebprotEnabled(config)) {
        CDebprotOutput output(config);
        printDebprotPrefix(output.getStream());
        if (name)
            output.getStream()->write(name, -1);
        while (--size >= 0)
            printToStream(output.getStream(), g_byteFormat, *data++);
        output.getStream()->write(g_lineEnd, 1);
    }
}
