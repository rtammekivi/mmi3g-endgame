/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "navDatabase.h"
#include "navLists.h"

int printText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
int renameFile(const char *name) __asm__("FUN_08ebbda0");
void completeFileName(char *text, const char *name, unsigned int size) __asm__("FUN_08ebbdd0");

extern const char nINANotImplementedText[] __asm__("s_098923ac");
extern const char sourceIsNULLText[] __asm__("s_09892428");
extern const char emptyText[] __asm__("s_09892498");
extern const char emptyText2[] __asm__("s_098924a0");
extern const char sM5Text[] __asm__("s_0989249c");
extern const char sP5Text[] __asm__("s_098924a8");
extern const char sPRFilenameCompleteFilenameMaxlenText[] __asm__("s_098924ac");

int renameFile(const char *name)
{
    XAC_TRACE(nINANotImplementedText, -1, 761, name);
    return -1;
}

void completeFileName(char *text, const char *name, unsigned int size)
{
    if (!name) {
        navTrace(xacTraceChannel, sourceIsNULLText, -1, 1324);
        return;
    }
    int separators = 0;
    int hasExtension = 0;
    for (unsigned int i = 0; i <= size; i++) {
        char letter = name[i];
        if (letter == '.') {
            hasExtension = 1;
            break;
        }
        if (letter == '_')
            separators++;
        else if (!letter)
            break;
    }
    if (hasExtension)
        printText(text, size, emptyText, name);
    else if (separators > 2)
        printText(text, size, emptyText2, name, sM5Text);
    else
        printText(text, size, emptyText2, name, sP5Text);
    navTrace(navInfo, sPRFilenameCompleteFilenameMaxlenText, name, text, size);
}
