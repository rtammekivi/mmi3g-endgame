/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Z10hbListCopyI10gf_point_tEvPT_PKS1_i=0x083c3550 _ZN7CHBListI10gf_point_tE6insertEiiPKS0_=0x083c35cc _ZdaPv=0x0807e79c _Znaj=0x0807e760 memcpy=0x08049910 */
#include "../hb/CHBList.h"
#include "gf.h"

extern const char s_file[] __asm__("s_094f2d90");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

template <> void hbListCopy(gf_point_t *target, const gf_point_t *source, int count)
{
    if ((target == 0 || source == 0 || count < 0) != 0) {
        hbAssertFailed(51, s_file);
        return;
    }
    while (count-- > 0)
        target[count] = source[count];
}

template void CHBList<gf_point_t>::insert(int index, int n, const gf_point_t *values);
