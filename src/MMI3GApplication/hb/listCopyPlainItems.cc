/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 __movstrSI12_i4=0x0804d180 _ZN7CHBListI12DabFrequencyEC1ERKS1_=0x0916d318 _ZN12DabFrequencyC1Ev=0x09077118 _Z10hbListCopyI12DabFrequencyEvPT_PKS1_i=0x088b9218 _ZN7CHBListI16DabEnsembleEntryEC1ERKS1_=0x0916d3e4 _ZN16DabEnsembleEntryC1Ev=0x09077154 _Z10hbListCopyI16DabEnsembleEntryEvPT_PKS1_i=0x088b6d24 memcpy=0x08049910 _ZN7CHBListI12TunerStationEC1ERKS1_=0x0912aa38 _ZN12TunerStationC1Ev=0x0907344c _ZN12TunerStationC1ERKS_=0x09073478 _Z10hbListCopyI12TunerStationEvPT_PKS1_i=0x087e27a4 _ZN7CHBListI11TunerPresetEC1ERKS1_=0x0912ae04 _ZN11TunerPresetC1Ev=0x09073888 _ZN11TunerPresetC1ERKS_=0x090738a4 _Z10hbListCopyI11TunerPresetEvPT_PKS1_i=0x087e2ec0 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct DabFrequency {
    DabFrequency();

    int m_0[3];
};

struct DabEnsembleEntry {
    DabEnsembleEntry();

    int m_0[12];
};

struct TunerStation {
    TunerStation();
    TunerStation(const TunerStation &other);
    ~TunerStation();

    int m_0[4];
};

struct TunerPreset {
    TunerPreset();
    TunerPreset(const TunerPreset &other);

    int m_0[5];
};

template CHBList<DabFrequency>::CHBList(const CHBList &other);
template CHBList<DabEnsembleEntry>::CHBList(const CHBList &other);
template CHBList<TunerStation>::CHBList(const CHBList &other);
template CHBList<TunerPreset>::CHBList(const CHBList &other);
