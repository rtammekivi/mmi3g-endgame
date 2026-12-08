/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN9R0868b4e0C1Ev=0x086128e4 _ZN9R0868b4e0D1Ev=0x0860a544 _Z10hbListCopyI9R0868b4e0EvPT_PKS1_i=0x0861c24c _ZN7CHBListI9R0868b4e0E7reserveEi=0x0868b4e0 _ZN9R0868b938C1Ev=0x0868ad04 _ZN9R0868b938D1Ev=0x0868a3bc _Z10hbListCopyI9R0868b938EvPT_PKS1_i=0x0868b8bc _ZN7CHBListI9R0868b938E7reserveEi=0x0868b938 _ZN9R086a34a0C1Ev=0x0861e660 _ZN9R086a34a0D1Ev=0x0861da30 _Z10hbListCopyI9R086a34a0EvPT_PKS1_i=0x08620930 _ZN7CHBListI9R086a34a0E7reserveEi=0x086a34a0 _ZN9R086c7f00C1Ev=0x086c79cc _ZN9R086c7f00D1Ev=0x08609ae0 _Z10hbListCopyI9R086c7f00EvPT_PKS1_i=0x086c7e84 _ZN7CHBListI9R086c7f00E7reserveEi=0x086c7f00 _ZN9R086ca838C1Ev=0x086c9bfc _ZN9R086ca838D1Ev=0x08609ae0 _Z10hbListCopyI9R086ca838EvPT_PKS1_i=0x086ca7bc _ZN7CHBListI9R086ca838E7reserveEi=0x086ca838 _ZN9R086d34c4C1Ev=0x086ab764 _ZN9R086d34c4D1Ev=0x08609ae0 _Z10hbListCopyI9R086d34c4EvPT_PKS1_i=0x086d31d8 _ZN7CHBListI9R086d34c4E7reserveEi=0x086d34c4 _ZN9R086eacf0C1Ev=0x0861e5dc _ZN9R086eacf0D1Ev=0x0861da70 _Z10hbListCopyI9R086eacf0EvPT_PKS1_i=0x08620674 _ZN7CHBListI9R086eacf0E7reserveEi=0x086eacf0 */
#include "CHBList.h"

struct R0868b4e0 {
    R0868b4e0();
    ~R0868b4e0();
    char m_d[16];
};
template void CHBList<R0868b4e0>::reserve(int n);

struct R0868b938 {
    R0868b938();
    ~R0868b938();
    char m_d[20];
};
template void CHBList<R0868b938>::reserve(int n);

struct R086a34a0 {
    R086a34a0();
    ~R086a34a0();
    char m_d[8];
};
template void CHBList<R086a34a0>::reserve(int n);

struct R086c7f00 {
    R086c7f00();
    ~R086c7f00();
    char m_d[24];
};
template void CHBList<R086c7f00>::reserve(int n);

struct R086ca838 {
    R086ca838();
    ~R086ca838();
    char m_d[32];
};
template void CHBList<R086ca838>::reserve(int n);

struct R086d34c4 {
    R086d34c4();
    ~R086d34c4();
    char m_d[28];
};
template void CHBList<R086d34c4>::reserve(int n);

struct R086eacf0 {
    R086eacf0();
    ~R086eacf0();
    char m_d[8];
};
template void CHBList<R086eacf0>::reserve(int n);
