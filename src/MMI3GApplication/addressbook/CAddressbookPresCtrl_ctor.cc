/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN13CAdbStateStubC2Ev=0x09121794 _ZN15CAdbActionQueueC1Ev=0x08882efc _ZN15CAdbServiceStubC2Ev=0x091237e0 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN17CAdbStartupActionC1EP20CAddressbookPresCtrl=0x08879ebc _ZN17CAddressbookEntryC1Ev=0x085bf2b0 _ZN17CProfMgrAdbClientC2EPKc=0x091ce964 _ZN20CAdbTefEventListenerC2Ev=0x0887d6f0 _ZN20CAddressbookPresCtrlC1Ev=0x08880c30 _ZN21CAddressbookEntryListC1Ev=0x0887a6cc _ZN21CAddressbookIdQueriesC1Ev=0x0887f380 _ZN21CAddressbookListEntryC1Ev=0x090731b8 _ZN21CAddressbookTEFWriterC1EP23CAddressbookTEFListenerRK9CHBStringS4_=0x088872a8 _ZN21CProfileManagerClientC2EPKc=0x0919e090 _ZN22CAddressbookListAnswerC1Ei=0x0887d660 _ZN22CDatabaseStartupClientC2EPKc=0x08f59b20 _ZN26CAddressbookCommandHandlerC1EP20CAddressbookPresCtrl=0x088833fc _ZN7CHBListIiEC1Ei=0x08069378 _ZN7CHBListIxEC1Ei=0x0887d62c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBIdListC1Ev=0x08787ffc _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CPresCtrlC2Ev=0x08075388 _ZTV16CADBViewListener=0x09682c6c _ZTV19CADBSpellerListener=0x09682c80 _ZTV20CAddressbookPresCtrl=0x09680408 _ZTV23CAddressbookTEFListener=0x09682c60 _ZTV23CHBDmsSqlClientListener=0x09930108 _Znwj=0x0807e738 */
#include "CHBTrace.h"
#include "CADBSpeller.h"
#include "CADBView.h"
#include "CAddressbookEntry.h"
#include "../profilemanager/CHBTimer.h"

extern const CHBTraceInfo traceCAddressbookPresCtrlCtor __asm__("d_09cff330");
extern const char s_09681704[];
extern const char s_0968171c[];
extern const char s_09681728[];
extern const char s_09681738[];
extern const char s_09681748[];
extern const char s_09681758[];
extern const char s_09681770[];

extern const char *const defaultVariant __asm__("d_09a3bb84");
extern const char *const tefDatabasePath __asm__("d_09a3bb88");
extern const char *const tefQuery __asm__("d_09a3bb8c");
const char *const &hmiVariant() __asm__("FUN_0804d424");
extern "C" int compareText(const char *a, const char *b) __asm__("FUN_0804bcd4");
CHBDmsSqlClient *dmsSqlClient(const CHBString &name) __asm__("FUN_08f5b488");

class CAddressbookPresCtrl;

template <> CHBList<int>::CHBList(int capacity);
template <> CHBList<int>::~CHBList();
template <> CHBList<long long>::CHBList(int capacity);
template <> CHBList<long long>::~CHBList();

class CHBIdList {
public:
    CHBIdList();

private:
    int m_0[5];
};

class CAddressbookIdQueries {
public:
    CAddressbookIdQueries();
    void insert(const int &type, const CHBString &query) __asm__("FUN_08880bf4");

private:
    int m_0[7];
};

class CAddressbookEntryList {
public:
    CAddressbookEntryList();

private:
    int m_0[87];
};

class CAddressbookListAnswer {
public:
    CAddressbookListAnswer(int capacity);

private:
    int m_0[12];
};

class CPresCtrl {
public:
    CPresCtrl();
    virtual ~CPresCtrl();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();

private:
    int m_4[4];
};

class CAdbServiceStub {
public:
    CAdbServiceStub();
    virtual ~CAdbServiceStub();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();

private:
    int m_4[36];
};

class CAdbStateStub {
public:
    CAdbStateStub();
    virtual ~CAdbStateStub();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();

private:
    int m_4[26];
};

class CServiceListener {
public:
    virtual ~CServiceListener();
    virtual void v2();
    virtual void v3();

private:
    int m_4[2];
};

class CProfileManagerClientService {
public:
    virtual ~CProfileManagerClientService();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();

private:
    int m_4[3];
};

class CProfileManagerClient : public CProfileManagerClientService, public CServiceListener {
public:
    CProfileManagerClient(const char *name);
    virtual ~CProfileManagerClient();
    void connect(unsigned mask, int notify) __asm__("FUN_0919e278");
};

class CProfMgrAdbClientService {
public:
    virtual ~CProfMgrAdbClientService();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();

private:
    int m_4[3];
};

class CProfMgrAdbClient : public CProfMgrAdbClientService, public CServiceListener {
public:
    CProfMgrAdbClient(const char *name);
    virtual ~CProfMgrAdbClient();
    void connect(unsigned mask, int notify) __asm__("FUN_091ceb4c");
};

class CDatabaseStartupClientService {
public:
    virtual ~CDatabaseStartupClientService();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();

private:
    int m_4[3];
};

class CDatabaseStartupClient : public CDatabaseStartupClientService, public CServiceListener {
public:
    CDatabaseStartupClient(const char *name);
    virtual ~CDatabaseStartupClient();
};

class CAddressbookTEFListener {
public:
    virtual void tefWritten();
};

class CAdbTefEventListener {
public:
    CAdbTefEventListener();
    virtual ~CAdbTefEventListener();
    virtual void rewriteTef();
    void listen() __asm__("FUN_0887a6ec");

private:
    int m_4[3];
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void expired();

private:
    int m_4[3];
};

class CAddressbookTEFWriter {
public:
    CAddressbookTEFWriter(CAddressbookTEFListener *listener, const CHBString &query, const CHBString &database);

private:
    int m_0[8];
};

class CAddressbookCommandHandler {
public:
    CAddressbookCommandHandler(CAddressbookPresCtrl *presCtrl);

private:
    int m_0[10];
};

class CAdbStartupAction {
public:
    CAdbStartupAction(CAddressbookPresCtrl *presCtrl);

private:
    int m_0[3];
};

class CAdbActionQueue {
public:
    CAdbActionQueue();
    void add(CAdbStartupAction *action) __asm__("FUN_08883278");

private:
    int m_0[9];
};

class CAddressbookPresCtrl : public CPresCtrl,
                             public CAdbServiceStub,
                             public CAdbStateStub,
                             public CProfileManagerClient,
                             public CProfMgrAdbClient,
                             public CDatabaseStartupClient,
                             public CHBDmsSqlClientListener,
                             public CAddressbookTEFListener,
                             public CADBViewListener,
                             public CADBSpellerListener,
                             public CAdbTefEventListener,
                             public CHBTimerListener {
public:
    CAddressbookPresCtrl();
    virtual ~CAddressbookPresCtrl();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();

private:
    CAddressbookPresCtrl *self() __asm__("FUN_08879db4");

    CHBTimer *m_timer;
    int m_entryRequest;
    CHBDmsSqlClient *m_dms;
    CHBDmsSqlView *m_personView;
    CHBList<int> m_types;
    int m_440;
    CHBString m_444;
    CHBDmsSqlView *m_idsView;
    CAddressbookIdQueries m_idQueries;
    CHBIdList m_ids;
    CHBIdList m_requestedIds;
    CHBList<long long> m_520;
    CHBDmsSqlView *m_listEntryView;
    CHBDmsSqlView *m_countView;
    int m_548;
    int m_552;
    CAddressbookEntry m_entry;
    CAddressbookEntryList m_entries;
    CAddressbookListEntry m_listEntry;
    CAddressbookListAnswer m_listAnswer;
    int m_1324;
    int m_1328;
    int m_1332;
    CHBString m_1336;
    int m_1340;
    CADBView *m_view;
    CADBSpeller *m_speller;
    int m_1352;
    int m_1356;
    int m_1360;
    CAddressbookTEFWriter *m_tefWriter;
    int m_1368;
    int m_1372;
    int m_isDefaultVariant;
    CAddressbookCommandHandler *m_handler;
    CHBString m_1384;
    CHBString m_1388;
    CAdbActionQueue m_actions;
};

CAddressbookPresCtrl::CAddressbookPresCtrl()
    : CProfileManagerClient(s_09681704),
      CProfMgrAdbClient(s_09681704),
      CDatabaseStartupClient(s_0968171c),
      m_timer(new CHBTimer(self())),
      m_entryRequest(0),
      m_dms(dmsSqlClient(s_0968171c)),
      m_personView(0),
      m_types(1),
      m_520(20),
      m_listEntryView(0),
      m_countView(0),
      m_548(1),
      m_listAnswer(6),
      m_1324(1),
      m_1328(-1),
      m_1340(1),
      m_view(0),
      m_speller(0),
      m_1352(0),
      m_1356(0),
      m_1360(0),
      m_tefWriter(0),
      m_1368(0),
      m_1372(0),
      m_isDefaultVariant(compareText(defaultVariant, hmiVariant()) == 0),
      m_handler(0)
{
    CHBTrace trace(&traceCAddressbookPresCtrlCtor);
    m_handler = new CAddressbookCommandHandler(this);
    m_tefWriter = new CAddressbookTEFWriter(this, tefQuery, tefDatabasePath);
    listen();
    CProfMgrAdbClient::connect(0xc0000000, 1);
    CProfMgrAdbClient::connect(0x80000000, 1);
    CProfMgrAdbClient::connect(0x80000001, 1);
    CProfMgrAdbClient::connect(0xc0000001, 1);
    CProfMgrAdbClient::connect(0xc0000003, 1);
    CProfMgrAdbClient::connect(0x80000003, 1);
    CProfMgrAdbClient::connect(0xc0000002, 1);
    CProfMgrAdbClient::connect(0xc0000004, 1);
    CProfMgrAdbClient::connect(0x80000004, 1);
    CProfMgrAdbClient::connect(0xc0000005, 1);
    CProfileManagerClient::connect(0xc0000000, 1);
    CProfileManagerClient::connect(0xc0000001, 1);
    m_idQueries.insert(VIEW_ALL, s_09681728);
    m_idQueries.insert(VIEW_PHONE, s_09681738);
    m_idQueries.insert(VIEW_NAVI, s_09681748);
    m_idQueries.insert(VIEW_TOP_DESTINATION, s_09681758);
    m_idQueries.insert(VIEW_VOICE_TAG, s_09681770);
    m_actions.add(new CAdbStartupAction(this));
}
