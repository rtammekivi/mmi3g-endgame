/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN20CHBDmsPendingRequestC1Ev=0x08f5b638 _ZN7CHBListI20CHBDmsPendingRequestEC1Ei=0x08f5b8f0 _ZN7CHBListI20CHBDmsPendingRequestE6insertEiiPKS0_=0x08f5c538 _Z10hbListCopyI20CHBDmsPendingRequestEvPT_PKS1_i=0x08f5c4c8 __movstrSI12_i4=0x0804d180 */
void *operator new[](__SIZE_TYPE__ size) throw();

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct CHBDmsPendingRequest {
    CHBDmsPendingRequest();
    int operator>(const CHBDmsPendingRequest &other) const __asm__("FUN_08f5b664");

    unsigned m_event;
    int m_request;
    void *m_listener;
};

template <> void hbListCopy(CHBDmsPendingRequest *dst, const CHBDmsPendingRequest *src, int n);

template CHBList<CHBDmsPendingRequest>::CHBList(int capacity);
template void CHBList<CHBDmsPendingRequest>::insert(int index, int n, const CHBDmsPendingRequest *values);

int CHBDmsPendingRequest::operator>(const CHBDmsPendingRequest &other) const
{
    int isAfter;
    if (m_event != other.m_event)
        isAfter = m_event > other.m_event;
    else if (m_request == -1 || other.m_request == -1)
        isAfter = m_listener > other.m_listener;
    else
        isAfter = m_request != other.m_request && m_request > other.m_request;
    return isAfter;
}
