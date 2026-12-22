/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN15CTIMRecordTimerC1Ev=0x0907c4b8 _Z10hbListCopyI15CTIMRecordTimerEvPT_PKS1_i=0x089a62d8 _ZN7CHBListI15CTIMRecordTimerE6insertEiiPKS0_=0x089a6488 _ZN20CTIMMessageFrequencyC1Ev=0x0907c540 _Z10hbListCopyI20CTIMMessageFrequencyEvPT_PKS1_i=0x089a6874 _ZN7CHBListI20CTIMMessageFrequencyE6insertEiiPKS0_=0x089a6a24 */

#include "CHBList.h"
#include "CTIMTunerPresCtrlImpl.h"

template <class T> void CHBList<T>::append(const T &value)
{
}

template void CHBList<CTIMRecordTimer>::insert(int index, int n, const CTIMRecordTimer *values);
template void CHBList<CTIMMessageFrequency>::insert(int index, int n, const CTIMMessageFrequency *values);
