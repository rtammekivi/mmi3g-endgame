/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "navDatabase.h"
#include "navLists.h"

int printText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
int renameFile(const char *name) __asm__("FUN_08ebbda0");
void completeFileName(char *text, const char *name, unsigned int size) __asm__("FUN_08ebbdd0");

extern const char nINANotImplementedText[] __asm__("s_098923ac");

int renameFile(const char *name)
{
    XAC_TRACE(nINANotImplementedText, -1, 761, name);
    return -1;
}

