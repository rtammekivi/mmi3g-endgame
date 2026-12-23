/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN17SConstituentStateC1Ev=0x08e5ebfa _Z10hbListCopyI17SConstituentStateEvPT_PKS1_i=0x08e602d8 _ZN7CHBListI17SConstituentStateE6insertEiiPKS0_=0x08e60354 _ZN15CFeatureTypeRefD1Ev=0x08e5a73c _ZN11STypeChangeC1Ev=0x08e62c10 _Z10hbListCopyI11STypeChangeEvPT_PKS1_i=0x08e63ac4 _ZN7CHBListI11STypeChangeE6insertEiiPKS0_=0x08e63b40 _ZN7CHBListI11STypeChangeED1Ev=0x08e63108 _ZN13SFreezerEntryC1Ev=0x0868ad8c _ZN13SFreezerEntryC1ERKS_=0x08e76654 _Z10hbListCopyI13SFreezerEntryEvPT_PKS1_i=0x0868c0a8 _ZN7CHBListI13SFreezerEntryEC1ERKS1_=0x08e766b0 */
#include "CHBList.h"

struct SConstituentState {
    SConstituentState();

    int m_0[4];
};

class CFeatureTypeRef {
public:
    ~CFeatureTypeRef();

private:
    void *m_type;
};

struct STypeChange {
    STypeChange();
    STypeChange &operator=(const STypeChange &other) __asm__("FUN_08e63a94");

    int m_0[3];
    CFeatureTypeRef m_type;
};

struct SFreezerEntry {
    SFreezerEntry();
    SFreezerEntry(const SFreezerEntry &other);
    ~SFreezerEntry();

    int m_0[2];
};

template <> void hbListCopy(SConstituentState *to, const SConstituentState *from, int n);
template <> void hbListCopy(STypeChange *to, const STypeChange *from, int n);
template <> void hbListCopy(SFreezerEntry *to, const SFreezerEntry *from, int n);
template void CHBList<SConstituentState>::insert(int index, int n, const SConstituentState *values);
template void CHBList<STypeChange>::insert(int index, int n, const STypeChange *values);
template CHBList<STypeChange>::~CHBList();
template CHBList<SFreezerEntry>::CHBList(const CHBList &other);
