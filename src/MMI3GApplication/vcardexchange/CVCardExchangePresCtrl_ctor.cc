/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV22CVCardExchangePresCtrl=0x09690280 _ZTV16CADBViewListener=0x09682c6c _ZTV19CADBSpellerListener=0x09682c80 _ZTV23CHBDmsSqlClientListener=0x09930108 _ZN22CVCardExchangePresCtrlC1Ev=0x088a5598 _ZN22CVCardExchangePresCtrlD0Ev=0x088a2cbc _ZN22CVCardExchangePresCtrlD1Ev=0x088a309c _ZN15CHBThreadAccessC2Ev=0x08075388 _ZN15CHBThreadAccessD2Ev=0x080753b4 _ZN21CSPHVCardExchangeStubC2Ev=0x091c36fc _ZN21CSPHVCardExchangeStubD2Ev=0x091c373c _ZN20CSPVCardExchangeStubC2Ev=0x091d3a30 _ZN20CSPVCardExchangeStubD2Ev=0x091d3a5c _ZN18CSPVCardClientBaseC2EPv=0x091c78a4 _ZN18CSPVCardClientBaseD2Ev=0x091c7910 _ZN23CSPProfMgrAdbClientBaseC2EPv=0x091ce964 _ZN23CSPProfMgrAdbClientBaseD2Ev=0x091ce9d0 _ZN28CSPHProfileManagerClientBaseC2EPv=0x0919e090 _ZN28CSPHProfileManagerClientBaseD2Ev=0x0919e0fc _ZN26CSGMediaDetectorClientBaseC2EPv=0x08fb6ff0 _ZN26CSGMediaDetectorClientBaseD2Ev=0x08fb705c _ZN23CHBDmsSqlClientListenerD2Ev=0x08f5b1f4 _ZN14CHBJobListenerC2Ev=0x088a1fdc _ZN14CHBJobListenerD2Ev=0x088a1fbc _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN11CStringListC1Ev=0x080642b0 _ZN11CStringListD1Ev=0x0804d4b0 _ZN13CVCardQueriesC1Ei=0x088a33fc _ZN13CVCardQueriesD1Ev=0x088a2be8 _ZN16CVCardMountPathsC1Ei=0x088a34e8 _ZN16CVCardMountPathsD1Ev=0x088a2bb8 _ZN16CVCardFileCountsC1Ei=0x088a35b8 _ZN16CVCardFileCountsD1Ev=0x088a2b88 _ZN7CHBListIxEC1Ev=0x08787ffc _ZN7CHBListIxED1Ev=0x08788060 _ZN7CHBListIyEC1Ei=0x087dbd48 _ZN7CHBListIyED1Ev=0x080afab8 _ZN7CHBListIP17CAddressbookEntryEC1Ei=0x088a204c _ZN7CHBListIP17CAddressbookEntryED1Ev=0x088a1d78 _ZN7CHBListIP17CAddressbookEntryEixEi=0x088a2400 _ZN17CAddressbookEntryC1Ev=0x085bf2b0 _ZN17CAddressbookEntryD1Ev=0x085bd820 _ZN15CHBWorkerThreadC1EPKci=0x08c77d14 _ZN15CHBWorkerThreadD1Ev=0x08c779a4 _ZN12CVCardParserC1EP7CHBListIP17CAddressbookEntryEPKS0_IyE=0x088a652c _ZN12CVCardParserD1Ev=0x088a6618 _ZN15CAdbActionQueueC1Ev=0x08882efc _ZN15CAdbActionQueueD1Ev=0x08882e9c _ZN8CADBViewC1EP16CADBViewListenerRKi=0x08886d8c _ZN11CADBSpellerC1EP19CADBSpellerListenerRKi=0x0888560c _ZN20CVCardCommandHandlerC1EP22CVCardExchangePresCtrl=0x088a95f4 _ZN14CStartupActionC1EP22CVCardExchangePresCtrl=0x088a08ec */

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CVCardExchangePresCtrl.h"

extern const char telephonyName[] __asm__("s_09690cfc");
extern const char profileManagerName[] __asm__("s_09690d10");
extern const char mediaDetectorName[] __asm__("s_09690d28");
extern const char addressbookName[] __asm__("s_09690d38");
extern const char threadName[] __asm__("s_09690d44");
extern const char selectUsbText[] __asm__("s_09690d5c");
extern const char selectSdCardLeftText[] __asm__("s_09690d70");
extern const char selectSdCardRightText[] __asm__("s_09690d8c");

template <> CHBList<long long>::CHBList();
template <> CHBList<long long>::~CHBList();
template <> CHBList<unsigned long long>::CHBList(int capacity);
template <> CHBList<unsigned long long>::~CHBList();
template <> CHBList<CAddressbookEntry *>::CHBList(int capacity);
template <> CHBList<CAddressbookEntry *>::~CHBList();
template <> CAddressbookEntry *&CHBList<CAddressbookEntry *>::operator[](int i);

CHBDmsSqlClient *findSqlClient(const CHBString &name) __asm__("FUN_08f5b488");

class CStartupAction : public CAdbAction {
public:
    CStartupAction(CVCardExchangePresCtrl *presCtrl);
};

CVCardExchangePresCtrl::CVCardExchangePresCtrl()
    : CSPVCardClientBase((void *)telephonyName), CSPProfMgrAdbClientBase((void *)profileManagerName),
      CSPHProfileManagerClientBase((void *)profileManagerName),
      CSGMediaDetectorClientBase((void *)mediaDetectorName), m_dms(findSqlClient(addressbookName)),
      m_view(0), m_speller(0), m_queries(3), m_mountPaths(3), m_fileCounts(3), m_source(STORAGE_USB),
      m_destination(STORAGE_USB), m_hashcodes(100), m_fileNameView(0), m_hashcodeView(0), m_candidateView(0),
      m_entries(0), m_commandHandler(0), m_thread(threadName, 1), m_usbState(0), m_sdCardLeftState(0),
      m_sdCardRightState(0), m_viewType(VIEW_NONE), m_spellerType(VIEW_NONE), m_parser(&m_entries, &m_hashcodes)
{
    CHBJobListener::connect();
    bool start = true;
    CSPProfMgrAdbClientBase::request(0xc0000000, start);
    CSPHProfileManagerClientBase::request(0xc0000002, start);
    CSPHProfileManagerClientBase::request(0xc0000000, start);
    CSPHProfileManagerClientBase::request(0xc0000006, start);
    CSPProfMgrAdbClientBase::request(0xc0000004, start);
    CSPProfMgrAdbClientBase::request(0xc0000002, start);
    m_view = new CADBView(this, start);
    m_speller = new CADBSpeller(this, start);
    m_commandHandler = new CVCardCommandHandler(this);
    m_queries.insert(STORAGE_USB, selectUsbText);
    m_queries.insert(STORAGE_SD_CARD_LEFT, selectSdCardLeftText);
    m_queries.insert(STORAGE_SD_CARD_RIGHT, selectSdCardRightText);
    m_mountPaths.insert(STORAGE_USB, &m_usbPath);
    m_mountPaths.insert(STORAGE_SD_CARD_LEFT, &m_sdCardLeftPath);
    m_mountPaths.insert(STORAGE_SD_CARD_RIGHT, &m_sdCardRightPath);
    m_fileCounts.insert(STORAGE_USB, 0);
    m_fileCounts.insert(STORAGE_SD_CARD_LEFT, 0);
    m_fileCounts.insert(STORAGE_SD_CARD_RIGHT, 0);
    CSPHVCardExchangeStub::setUSBState(0);
    CSPHVCardExchangeStub::setSdCardLeftState(0);
    CSPHVCardExchangeStub::setSdCardRightState(0);
    m_actions.post(new CStartupAction(this));
}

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
