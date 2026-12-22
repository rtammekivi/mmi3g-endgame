/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
#include "CPatternType.h"

extern const char sourceFileBKClass[] __asm__("s_0986e8bc");
extern CFeatureRef typeClasses[] __asm__("d_09d115f8");

void appendType(int *types, const CFeatureRef &type) __asm__("FUN_08e5c534");
void collectTypes(unsigned long long classes, int *types) __asm__("FUN_08e72d3c");

void collectTypes(unsigned long long classes, int *types)
{
    for (int i = 0; classes; classes >>= 1, i++) {
        if ((unsigned)classes & 1) {
            if (!typeClasses[i].m_node)
                hbAssertFailed(102, sourceFileBKClass);
            appendType(types, typeClasses[i]);
        }
    }
}
