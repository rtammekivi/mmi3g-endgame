/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN7CHBListI11CPlayerItemEC1ERKS1_=0x085d5ffc _Z10hbListCopyI11CPlayerItemEvPT_PKS1_i=0x085d5f80 _ZN11CPlayerItemC1Ev=0x085d4334 _ZN7CHBListI14CPlayerFeatureEC1ERKS1_=0x085d7574 _Z10hbListCopyI14CPlayerFeatureEvPT_PKS1_i=0x085d74f8 _ZN14CPlayerFeatureC1Ev=0x085d43d0 _ZN7CHBListI15CDisplayContextEC1ERKS1_=0x085f5f68 _Z10hbListCopyI15CDisplayContextEvPT_PKS1_i=0x085ec5c4 _ZN20CDisplayConfigurationC1Ev=0x085e71cc _ZN21CDisplayConfigurationC1Ev=0x085e71cc _ZN21CDisplayConfigurationC1ERKS_=0x085e77b8 */
#include "CHBString.h"
#include "CHBList.h"

struct CPlayerItem {
    CPlayerItem();

    int m_0;
    int m_4;
    CHBString m_8;
    CHBString m_12;
    CHBString m_16;
    CHBString m_20;
    CHBString m_24;
    CHBString m_28;
    CHBString m_32;
    CHBString m_36;
    CHBString m_40;
};

template CHBList<CPlayerItem>::CHBList(const CHBList &other);

struct CPlayerFeature {
    CPlayerFeature();

    CHBString m_name;
    int m_4;
    short m_8;
};

template CHBList<CPlayerFeature>::CHBList(const CHBList &other);

struct CDisplayConfiguration {
    CDisplayConfiguration();
    CDisplayConfiguration(const CDisplayConfiguration &other);
    ~CDisplayConfiguration();
    int m_0[4];
};

struct CDisplayContext {
    int m_id;
    CDisplayConfiguration m_configuration;
};

template CHBList<CDisplayContext>::CHBList(const CHBList &other);
