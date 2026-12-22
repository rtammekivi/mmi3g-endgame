/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 memcpy=0x08049910 _ZN7CHBListIiEC1ERKS0_=0x080bbb08 */
#include "CHBList.h"

extern "C" void *memcpy(void *destination, const void *source, unsigned size);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_file[] __asm__("s_093e0c5c");

static inline int isMissing(const int *destination, const int *source)
{
    return destination == 0 || source == 0;
}

template <> inline void hbListCopy(int *destination, const int *source, int amount)
{
    if (isMissing(destination, source) || amount < 0)
        hbAssertFailed(159, s_file);
    else if (amount > 0)
        memcpy(destination, source, amount * sizeof(int));
}

template CHBList<int>::CHBList(const CHBList<int> &other);
