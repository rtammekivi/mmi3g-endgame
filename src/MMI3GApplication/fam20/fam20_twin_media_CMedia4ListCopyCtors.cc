/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN7CHBListI9R0810d884EC1ERKS1_=0x0810d884 _Z10hbListCopyI9R0810d884EvPT_PKS1_i=0x080d8544 _ZN7CHBListI9R0838bda0EC1ERKS1_=0x0838bda0 _Z10hbListCopyI9R0838bda0EvPT_PKS1_i=0x0838bd24 _ZN7CHBListI9R0856a3b4EC1ERKS1_=0x0856a3b4 _Z10hbListCopyI9R0856a3b4EvPT_PKS1_i=0x0856a338 */
#include "CHBList.h"

struct R0810d884 {
    char m_d[16];
};

template CHBList<R0810d884>::CHBList(const CHBList &other);


struct R0838bda0 {
    char m_d[16];
};

template CHBList<R0838bda0>::CHBList(const CHBList &other);


struct R0856a3b4 {
    char m_d[16];
};

template CHBList<R0856a3b4>::CHBList(const CHBList &other);

