/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "scoutError.h"

extern const char s_optionError[] __asm__("s_094270d4");

class CScoutOption;

class CScoutOptionTable {
public:
    void add(const CScoutOption *option) __asm__("FUN_0823b3bc");
};

extern CScoutOptionTable *scoutOptionTable __asm__("d_09a32a94");

void addScoutOption(const CScoutOption *option) __asm__("FUN_0823bd84");

void addScoutOption(const CScoutOption *option)
{
    if (!option) {
        SCOUT_ERROR(s_optionError, 25, 899);
        return;
    }
    scoutOptionTable->add(option);
}
