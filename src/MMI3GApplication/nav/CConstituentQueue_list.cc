/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c __movstrSI12_i4=0x0804d180 _ZN16CConstituentItemC1Ev=0x08e5ebd0 _Z10hbListCopyI16CConstituentItemEvPT_PKS1_i=0x08e5f8d4 _ZN7CHBListI16CConstituentItemE6insertEiiPKS0_=0x08e5f944 _ZN21CConstituentQueueBaseC2Ei=0x0808489c _ZN17CConstituentQueueC1Ei=0x08e5f664 */
#include "CHBList.h"

class CFeature;

class CConstituentItem {
public:
    CConstituentItem();

private:
    CFeature *m_feature;
    int m_order;
    int m_8;
};

template void CHBList<CConstituentItem>::insert(int index, int n, const CConstituentItem *values);

class CConstituentQueueBase {
public:
    CConstituentQueueBase(int capacity);

protected:
    int m_count;
    int m_capacity;
};

class CConstituentQueue : public CConstituentQueueBase {
public:
    CConstituentQueue(int capacity);

private:
    void init() {}

    CConstituentItem *m_items;
    CConstituentItem m_default;
};

CConstituentQueue::CConstituentQueue(int capacity)
    : CConstituentQueueBase(capacity), m_items(new CConstituentItem[m_capacity])
{
    init();
}
