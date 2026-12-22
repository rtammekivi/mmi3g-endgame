/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN12CDvdLanguageC1Ev=0x083f2cd0 _ZN12CDvdLanguageC1ERKS_=0x08457404 _Z10hbListCopyI15CDvdAudioStreamEvPT_PKS1_i=0x083f3b38 _Z10hbListCopyI12CDvdSubtitleEvPT_PKS1_i=0x083f3ef8 _ZN7CHBListI15CDvdAudioStreamE7reserveEi=0x0845a2fc _ZN7CHBListI12CDvdSubtitleE7reserveEi=0x0845a414 _ZN7CHBListI15CDvdAudioStreamEC1ERKS1_=0x08457998 _ZN7CHBListI12CDvdSubtitleEC1ERKS1_=0x08457ae0 _ZN7CHBListI15CDvdAudioStreamE6insertEiiPKS0_=0x083f3bb4 _ZN7CHBListI12CDvdSubtitleE6insertEiiPKS0_=0x083f3f68 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "CHBList.h"

struct CDvdLanguage {
    CDvdLanguage();
    CDvdLanguage(const CDvdLanguage &language);

    short m_code;
};

struct CDvdAudioStream {
    int m_format;
    int m_channels;
    int m_sampleRate;
    CDvdLanguage m_language;
    int m_extension;
    int m_index;
};

struct CDvdSubtitle {
    CDvdLanguage m_language;
    int m_extension;
    int m_index;
};

template void CHBList<CDvdAudioStream>::reserve(int n);
template void CHBList<CDvdSubtitle>::reserve(int n);
template void CHBList<CDvdAudioStream>::insert(int index, int n, const CDvdAudioStream *values);
template void CHBList<CDvdSubtitle>::insert(int index, int n, const CDvdSubtitle *values);
