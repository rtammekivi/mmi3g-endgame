/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop -fno-regmove */
#include "mmiLibrary.h"

enum { ANY_LANGUAGE = -1, IS_LOWER_ALLOWED = 1 };

int readNameLevel(unsigned name, int *level) __asm__("FUN_0827a0f0");
int readHigherArea(unsigned name, unsigned *area) __asm__("FUN_0827a864");
unsigned nameInLanguage(unsigned name, int language, int *foundLanguage) __asm__("FUN_08eda050");
unsigned parentName(unsigned name, int level, int language, int flags) __asm__("FUN_08eda128");
static inline int isLowerAllowed(int flags) { return flags & IS_LOWER_ALLOWED; }

unsigned parentName(unsigned name, int level, int language, int flags)
{
    int current;
    if (!isNameId(name) || readNameLevel(name, &current) == -1)
        return NO_NAME;
    if (current == level)
        return name;
    for (int error = readHigherArea(name, &name); !error && isNameId(name); error = readHigherArea(name, &name)) {
        if (readNameLevel(name, &current) == -1)
            continue;
        if (current < level) {
            if (isLowerAllowed(flags))
                return name;
            return NO_NAME;
        }
        if (current == level) {
            if (language != ANY_LANGUAGE)
                name = nameInLanguage(name, language, 0);
            return name;
        }
    }
    return NO_NAME;
}
