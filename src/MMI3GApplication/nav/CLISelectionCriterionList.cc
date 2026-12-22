/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN17SCriterionElementC1Ev=0x08e3b674 _Z10hbListCopyI17SCriterionElementEvPT_PKS1_i=0x081d8954 _ZN7CHBListI17SCriterionElementE7reserveEi=0x081e3908 _ZN7CHBListI17SCriterionElementE6resizeEiRKS0_=0x081e39d4 _ZN7CHBListI17SCriterionElementE6insertEiiPKS0_=0x081e3a90 */
#include "CHBList.h"

struct SCriterionElement {
    SCriterionElement();
    virtual ~SCriterionElement();

    int m_type;
    int m_isValid;
    int m_isMandatory;
};

template void CHBList<SCriterionElement>::reserve(int n);
template void CHBList<SCriterionElement>::resize(int n, const SCriterionElement &fill);
template void CHBList<SCriterionElement>::insert(int index, int n, const SCriterionElement *values);
