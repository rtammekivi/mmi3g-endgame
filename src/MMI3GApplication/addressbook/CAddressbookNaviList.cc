/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZTV17CAddressbookPhone=0x0957c29c _ZTV17CAddressbookEntry=0x0957c2b0 _ZTV19CAddressbookAddress=0x0957c2d4 _ZTV16CAddressbookNavi=0x0957c2f4 _ZN17CAddressbookPhoneC1Ev=0x085bd1a8 _ZN17CAddressbookPhoneD1Ev=0x085bd210 _ZN19CAddressbookAddressC1Ev=0x085bf414 _ZN19CAddressbookAddressC1ERKS_=0x085bf44c _ZN19CAddressbookAddressD1Ev=0x085bf4d0 _ZN16CAddressbookNaviC1Ev=0x085bfd98 _ZN16CAddressbookNaviC1ERKS_=0x085bfe04 _ZN16CAddressbookNaviD1Ev=0x085bfd48 _ZN16CAddressbookNameC1Ev=0x085bf8a4 _ZN16CAddressbookNameD1Ev=0x085bf930 _ZN15CAddressbookUrlC1Ev=0x085c0080 _ZN15CAddressbookUrlD1Ev=0x085c00f4 _ZN14CNaviContainerC1Ev=0x085cfef0 _ZN14CNaviContainerC1ERKS_=0x0856a454 _ZN14CNaviContainerD1Ev=0x0855e270 _ZN17CAddressbookEntryC1Ev=0x085bf2b0 _ZN7CHBListI17CAddressbookPhoneEC1Ei=0x085bd474 _ZN7CHBListI17CAddressbookPhoneED1Ev=0x085bd638 _ZN7CHBListI19CAddressbookAddressEC1Ei=0x085bd4e4 _ZN7CHBListI19CAddressbookAddressED1Ev=0x085bd694 _ZN7CHBListI16CAddressbookNaviEC1Ei=0x085bd554 _ZN7CHBListI16CAddressbookNaviED1Ev=0x085bd6f0 _ZN7CHBListI15CAddressbookUrlEC1Ei=0x085bd5c8 _ZN7CHBListI15CAddressbookUrlED1Ev=0x085bd74c */
#define CHBLIST_CTOR_OUT_OF_LINE
#pragma interface

#include "CAddressbookEntry.h"

template <> void hbListCopy<CAddressbookNavi>(CAddressbookNavi *dst, const CAddressbookNavi *src, int n) __asm__("FUN_085bdaac");

template <> CHBList<CAddressbookNavi>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new CAddressbookNavi[m_capacity])), m_default()
{
}

template <> void CHBList<CAddressbookNavi>::reserve(int n)
{
    if (m_capacity < n) {
        CAddressbookNavi *old = m_data;
        CAddressbookNavi *data = new CAddressbookNavi[n];
        if (m_count > 0 && m_data != 0)
            hbListCopy(data, m_data, m_count);
        m_data = data;
        m_capacity = n;
        if (old)
            delete[] old;
    }
}
