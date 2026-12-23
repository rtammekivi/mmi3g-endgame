/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/srv_drivehandler/hb */
/* asmtree-syms: __movstrSI12_i4=0x08074460 _Znaj=0x080550c8 _ZdaPv=0x08055104 _ZN17CHBSubscriptionIdC1Ev=0x08043c44 _ZN17CHBSubscriptionIdD1Ev=0x08043bb6 _Z10hbListCopyI17CHBSubscriptionIdEvPT_PKS1_i=0x08044168 _ZN7CHBListI17CHBSubscriptionIdE6insertEiiPKS0_=0x080441e4 _Z10hbListCopyIP9CHBTargetEvPT_PKS2_i=0x08047084 _ZN7CHBListIP9CHBTargetE6insertEiiPKS1_=0x080475e8 _ZN7CHBListIP9CHBTargetE6appendERKS1_=0x080476e8 _ZN7CHBListIP11CHBReceiverE7reserveEi=0x08049574 _ZN7CHBListIP11CHBReceiverE6resizeEiRKS1_=0x080495e4 _ZN7CHBListI15CHBTimerContextEixEi=0x08057e44 _ZN12CHBComponentD1Ev=0x08043e14 _ZN7CHBListI12CHBComponentED1Ev=0x08043e24 */
#include "CHBList.h"

template <class T> void CHBList<T>::append(const T &value)
{
    insert(m_count, 1, &value);
}

struct CHBSubscriptionId {
    CHBSubscriptionId();
    ~CHBSubscriptionId();
    CHBSubscriptionId &operator=(const CHBSubscriptionId &other) __asm__("FUN_0804414c");
    int m_0[2];
};

template void CHBList<CHBSubscriptionId>::insert(int index, int n, const CHBSubscriptionId *values);

class CHBTarget;
template void CHBList<CHBTarget *>::append(CHBTarget *const &value);
template void CHBList<CHBTarget *>::insert(int index, int n, CHBTarget *const *values);

class CHBReceiver;
template <> void CHBList<CHBReceiver *>::reserve(int n);
template void CHBList<CHBReceiver *>::resize(int n, CHBReceiver *const &fill);

struct CHBTimerContext {
    int m_0[7];
};

template CHBTimerContext &CHBList<CHBTimerContext>::operator[](int i);

struct CHBComponent {
    ~CHBComponent();
    int m_0[2];
};

template CHBList<CHBComponent>::~CHBList();
