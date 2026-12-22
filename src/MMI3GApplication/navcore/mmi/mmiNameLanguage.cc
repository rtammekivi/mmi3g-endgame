/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: strlen=0x0804cc08 memmove=0x0804929c */
#include "mmiLibrary.h"

extern const char s_noTimeZone[] __asm__("s_098a1db0");

extern "C" unsigned strlen(const char *text);
extern "C" void *memmove(void *to, const void *from, unsigned size);

int readMainName(unsigned name, unsigned *main) __asm__("FUN_0827b38c");
int readNextAlias(unsigned name, unsigned *alias) __asm__("FUN_0827b510");
int readNameLanguage(unsigned name, int *language) __asm__("FUN_08279f2c");
int compareText(const char *first, const char *second) __asm__("FUN_0804bcd4");
int readTimeZoneName(unsigned way, unsigned *name, int *kind) __asm__("FUN_082754d0");
unsigned nameInLanguage(unsigned name, int language, int *foundLanguage) __asm__("FUN_08eda050");
int readTimeZone(unsigned way, char *text, int size) __asm__("FUN_08edaf50");

unsigned nameInLanguage(unsigned name, int language, int *foundLanguage)
{
    int current;
    if (foundLanguage)
        *foundLanguage = 0;
    if (readNameLanguage(name, &current)) {
        mmiTrace(&traceMmiParameter, s_mmiLibrary, 2947, name);
        return NO_NAME;
    }
    if (current != language) {
        unsigned alias = name;
        int aliasLanguage = current;
        for (int error = readMainName(name, &alias); !error && isNameId(alias); error = readNextAlias(alias, &alias)) {
            if (readNameLanguage(alias, &aliasLanguage)) {
                mmiTrace(&traceMmiParameter, s_mmiLibrary, 2958, alias);
            } else if (aliasLanguage == language) {
                name = alias;
                current = aliasLanguage;
                break;
            }
        }
    }
    if (foundLanguage)
        *foundLanguage = current;
    return name;
}

int readTimeZone(unsigned way, char *text, int size)
{
    unsigned name;
    int kind;
    if (!(way & 0x7ffe)) {
        mmiTrace(&traceMmiParameter, s_mmiLibrary, 2982, -1);
        return -1;
    }
    if (readTimeZoneName(way, &name, &kind)) {
        mmiTrace(&traceMmiError, s_mmiLibrary, 2983, way);
        return -2;
    }
    if (!isNameId(name))
        return 1;
    if (readNameText(name, text, size))
        return 1;
    if (!compareText(text, s_noTimeZone))
        return 1;
    int length = strlen(text);
    if (length == 3) {
        mmiTrace(&traceMmiParameter, s_mmiLibrary, 2990, 0);
        return -2;
    }
    memmove(text, text + 3, length - 2);
    return 0;
}
