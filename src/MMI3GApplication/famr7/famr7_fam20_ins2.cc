/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN9E08faa898C1Ev=0x08474848 _Z10hbListCopyI9E08faa898EvPT_PKS1_i=0x084764dc _ZN9M08faa898D1Ev=0x08077774 _ZN7CHBListI9E08faa898E6insertEiiPKS0_=0x08faa898 _ZN9E08faabc4C1Ev=0x08475474 _Z10hbListCopyI9E08faabc4EvPT_PKS1_i=0x08476858 _ZN9M08faabc4D1Ev=0x080624a4 _ZN7CHBListI9E08faabc4E6insertEiiPKS0_=0x08faabc4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */

#include "CHBList.h"
struct M08faa898 {
    ~M08faa898();
};
struct E08faa898 {
    E08faa898();
    E08faa898 &operator=(const E08faa898 &e) __asm__("FUN_084764a4");
    char m_a[4];
    M08faa898 m_m;
    char m_b[11];
};
template void CHBList<E08faa898>::insert(int index, int n, const E08faa898 *values);

#include "CHBList.h"
struct M08faabc4 {
    ~M08faabc4();
};
struct E08faabc4 {
    E08faabc4();
    E08faabc4 &operator=(const E08faabc4 &e) __asm__("FUN_08476814");
    char m_a[16];
    M08faabc4 m_m;
    char m_b[15];
};
template void CHBList<E08faabc4>::insert(int index, int n, const E08faabc4 *values);
