/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "navNote.h"

void initNote(SNavNote *note, short number, const SNotePoint *point, const char *text, int first, int second,
    int third, int fourth, int fifth) __asm__("FUN_08eddb34");
int formatNote(char *text, int size, short number, const SNotePoint *point, const char *name, int first, int second,
    int third, int fourth, int fifth) __asm__("FUN_08eddfa4");

int formatNote(char *text, int size, short number, const SNotePoint *point, const char *name, int first, int second,
    int third, int fourth, int fifth)
{
    SNavNote note;
    initNote(&note, number, point, name, first, second, third, fourth, fifth);
    return writeNote(&note, text, size);
}
