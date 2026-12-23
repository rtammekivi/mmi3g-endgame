/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "mmiLibrary.h"

enum { LEVEL_DISTRICT = 9, ANY_LANGUAGE = -1, IS_LOWER_ALLOWED = 1 };

unsigned parentName(unsigned name, int level, int language, int flags) __asm__("FUN_08eda128");
int collectDistricts(const unsigned *names, int count, unsigned *districts, int size) __asm__("FUN_08eda858");

int collectDistricts(const unsigned *names, int count, unsigned *districts, int size)
{
    int found = 0;
    for (int i = 0; i < count; i++) {
        unsigned *place = &districts[found];
        *place = parentName(names[i], LEVEL_DISTRICT, ANY_LANGUAGE, IS_LOWER_ALLOWED);
        int j = 0;
        while (j < found && districts[j] != districts[found])
            j++;
        if (j >= found) {
            if (found < size)
                found++;
            else {
                mmiTrace(&traceMmiWarning, s_mmiLibrary, 1021, found);
                return found;
            }
        }
    }
    return found;
}
