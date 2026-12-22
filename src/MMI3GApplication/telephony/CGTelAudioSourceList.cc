/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _Z10hbListCopyI18STelAudioChannelIdEvPT_PKS1_i=0x0898d138 _ZN7CHBListI18STelAudioChannelIdE6insertEiiPKS0_=0x0898d1b4 */
#include "CHBList.h"

struct STelAudioChannelId {
    STelAudioChannelId() : m_connection(-2), m_active(0), m_channel(-1), m_released(1) {}

    int m_connection;
    signed char m_active;
    signed char m_channel;
    signed char m_released;
};

template void CHBList<STelAudioChannelId>::insert(int index, int n, const STelAudioChannelId *values);
