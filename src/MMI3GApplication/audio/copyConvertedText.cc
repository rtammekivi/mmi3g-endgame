/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: strlen=0x0804cc08 strncpy=0x0804b1ac */
#include "CHBString.h"

extern "C" {
unsigned strlen(const char *text);
char *strncpy(char *to, const char *from, unsigned size);
}

enum { CONVERTED_SIZE = 600 };

int convertText(const char *text, char *converted, unsigned length, unsigned size, int flags) __asm__("FUN_0804b350");

class CGAudioManagementDevCtrl {
public:
    void copyConvertedText(const CHBString &name, char *text, unsigned size) __asm__("FUN_085d453c");

private:
    bool isPlainText(const CHBString &text) __asm__("FUN_085d44d0");
    const char *toPlainText(const CHBString &text) __asm__("FUN_085d448c");
};

extern char convertedText[] __asm__("d_09a37c7c");

void CGAudioManagementDevCtrl::copyConvertedText(const CHBString &name, char *text, unsigned size)
{
    const char *source;
    if (isPlainText(name))
        source = name.c_str();
    else
        source = toPlainText(name);
    int result = 0;
    result = convertText(source, convertedText, (unsigned short)(strlen(source) + 1), CONVERTED_SIZE, result);
    if (text) {
        if (result != -1)
            strncpy(text, convertedText, size);
        else
            strncpy(text, source, size);
    }
}
