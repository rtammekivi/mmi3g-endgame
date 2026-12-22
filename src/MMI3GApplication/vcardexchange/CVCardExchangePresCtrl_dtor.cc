/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV22CVCardExchangePresCtrl=0x09690280 _ZTV16CADBViewListener=0x09682c6c _ZTV19CADBSpellerListener=0x09682c80 _ZTV23CHBDmsSqlClientListener=0x09930108 _ZN22CVCardExchangePresCtrlD0Ev=0x088a2cbc _ZN22CVCardExchangePresCtrlD1Ev=0x088a309c _ZN15CHBThreadAccessD2Ev=0x080753b4 _ZN21CSPHVCardExchangeStubD2Ev=0x091c373c _ZN20CSPVCardExchangeStubD2Ev=0x091d3a5c _ZN18CSPVCardClientBaseD2Ev=0x091c7910 _ZN23CSPProfMgrAdbClientBaseD2Ev=0x091ce9d0 _ZN28CSPHProfileManagerClientBaseD2Ev=0x0919e0fc _ZN26CSGMediaDetectorClientBaseD2Ev=0x08fb705c _ZN23CHBDmsSqlClientListenerD2Ev=0x08f5b1f4 _ZN14CHBJobListenerD2Ev=0x088a1fbc _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN11CStringListD1Ev=0x0804d4b0 _ZN13CVCardQueriesD1Ev=0x088a2be8 _ZN16CVCardMountPathsD1Ev=0x088a2bb8 _ZN16CVCardFileCountsD1Ev=0x088a2b88 _ZN7CHBListIxED1Ev=0x08788060 _ZN7CHBListIyED1Ev=0x080afab8 _ZN7CHBListIP17CAddressbookEntryED1Ev=0x088a1d78 _ZN7CHBListIP17CAddressbookEntryEixEi=0x088a2400 _ZN17CAddressbookEntryD1Ev=0x085bd820 _ZN15CHBWorkerThreadD1Ev=0x08c779a4 _ZN12CVCardParserD1Ev=0x088a6618 _ZN15CAdbActionQueueD1Ev=0x08882e9c */

#include "CVCardExchangePresCtrl.h"

template <> CHBList<long long>::~CHBList();
template <> CHBList<unsigned long long>::~CHBList();
template <> CHBList<CAddressbookEntry *>::~CHBList();
template <> CAddressbookEntry *&CHBList<CAddressbookEntry *>::operator[](int i);

CVCardExchangePresCtrl::~CVCardExchangePresCtrl()
{
    m_thread.stop();
    delete m_view;
    m_view = 0;
    delete m_speller;
    m_speller = 0;
    delete m_commandHandler;
    m_commandHandler = 0;
    CHBJobListener::disconnect();
    for (int i = 0; i < m_entries.count(); i++)
        delete m_entries[i];
}
