/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN16CTelephonyClientC2EPKc=0x091ca6b4 _ZN16CTelephonyClientD2Ev=0x091ca720 _ZN17CProfMgrPhoneStubC2Ev=0x091ccc30 _ZN17CProfMgrPhoneStubD2Ev=0x091ccc64 _ZN17CProfMgrStateStubC2Ev=0x091d26f8 _ZN17CProfMgrStateStubD2Ev=0x091d272c _ZN18CPersistenceClientC2EPKc=0x08718948 _ZN18CPersistenceClientD2Ev=0x087189b4 _ZN19CDatabaseStartupJobC1EP23CProfileManagerPresCtrl=0x088909b8 _ZN19CObjectAccessClientC2EPKc=0x08fdb13c _ZN19CObjectAccessClientD2Ev=0x08fdb1a8 _ZN19CProfMgrHeadsetStubC2Ev=0x091d10d0 _ZN19CProfMgrHeadsetStubD2Ev=0x091d10fc _ZN19CProfMgrServiceStubC2Ev=0x0919eeac _ZN19CProfMgrServiceStubD2Ev=0x0919ee7c _ZN20CProfMgrDatabaseStubC2Ev=0x091cef48 _ZN20CProfMgrDatabaseStubD2Ev=0x091cef84 _ZN22CDatabaseStartupClientC2EPKc=0x08f59b20 _ZN22CDatabaseStartupClientD2Ev=0x08f59b8c _ZN23CHBDmsSqlClientListenerD2Ev=0x08f5b1f4 _ZN23CProfileManagerJobQueueC1Ev=0x08882efc _ZN23CProfileManagerJobQueueD1Ev=0x08882e9c _ZN23CProfileManagerPresCtrlC1Ev=0x088955e8 _ZN23CProfileManagerPresCtrlD0Ev=0x08894dd4 _ZN23CProfileManagerPresCtrlD1Ev=0x088951e8 _ZN29CProfileManagerCommandHandlerC1EP23CProfileManagerPresCtrl=0x08899900 _ZN7CHBListI12CProfileInfoEC1Ei=0x08895508 _ZN7CHBListI12CProfileInfoED1Ev=0x08894b90 _ZN7CHBListI13CProfileIdentEC1Ei=0x08895578 _ZN7CHBListI13CProfileIdentED1Ev=0x08839524 _ZN7CHBListIiEC1Ei=0x08069378 _ZN7CHBListIiED1Ev=0x0804d504 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CPresCtrlC2Ev=0x08075388 _ZN9CPresCtrlD2Ev=0x080753b4 _ZTV23CHBDmsSqlClientListener=0x09930108 _ZTV23CProfileManagerPresCtrl=0x09689e08 _ZdlPv=0x0807e414 _Znwj=0x0807e738 */
#pragma interface

#include "CProfileManagerCommand.h"

extern const CHBTraceInfo traceCtor __asm__("d_09cffa48");
extern const char s_0968b2a8[];
extern const char s_0968b2bc[];
extern const char s_0968b2cc[];
extern const char s_0968b2d8[];

template <class T> class CHBList {
public:
    CHBList(int capacity);
    ~CHBList();

private:
    int m_count;
    int m_capacity;
    T *m_items;
    T m_default;
};

template <> class CHBList<int> {
public:
    CHBList(int capacity);
    ~CHBList();

private:
    int m_0[4];
};

struct CProfileInfo {
    int m_0[7];
};

struct CProfileIdent {
    int m_0[3];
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

class CProfMgrServiceStub {
public:
    CProfMgrServiceStub();
    virtual ~CProfMgrServiceStub();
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
    void setMaximumCacheSize(unsigned size) __asm__("FUN_0919fa48");
    void setMaximumTopDestEntries(unsigned count) __asm__("FUN_0919fa84");
    void setMaximumPhoneEntries(unsigned count) __asm__("FUN_0919fac0");
    void setMaximumLocalEntries(unsigned count) __asm__("FUN_0919fafc");

private:
    int m_4[55];
};

class CProfMgrPhoneStub {
public:
    CProfMgrPhoneStub();
    virtual ~CProfMgrPhoneStub();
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
    void setPhoneReady(int ready) __asm__("FUN_091cd1dc");

private:
    int m_4[28];
};

class CProfMgrDatabaseStub {
public:
    CProfMgrDatabaseStub();
    virtual ~CProfMgrDatabaseStub();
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
    void setDatabaseReady(int ready) __asm__("FUN_091cf700");
    void setActiveStorage(int storageId) __asm__("FUN_091cf82c");

private:
    int m_4[38];
};

class CProfMgrHeadsetStub {
public:
    CProfMgrHeadsetStub();
    virtual ~CProfMgrHeadsetStub();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();

private:
    int m_4[26];
};

class CProfMgrStateStub {
public:
    CProfMgrStateStub();
    virtual ~CProfMgrStateStub();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    void setDownloadState(int state) __asm__("FUN_091d28d8");

private:
    int m_4[28];
};

class CTelephonyClientService {
public:
    virtual ~CTelephonyClientService();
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

private:
    int m_4[3];
};

class CObjectAccessClientService {
public:
    virtual ~CObjectAccessClientService();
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
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();

private:
    int m_4[3];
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

class CPersistenceClientService {
public:
    virtual ~CPersistenceClientService();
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

private:
    int m_4[3];
};

class CServiceListener {
public:
    virtual ~CServiceListener();
    virtual void v2();
    virtual void v3();

private:
    int m_4[2];
};

class CTelephonyClient : public CTelephonyClientService, public CServiceListener {
public:
    CTelephonyClient(const char *name);
    virtual ~CTelephonyClient();
    void connect(unsigned mask, int notify) __asm__("FUN_091ca89c");
};

class CObjectAccessClient : public CObjectAccessClientService, public CServiceListener {
public:
    CObjectAccessClient(const char *name);
    virtual ~CObjectAccessClient();
    void connect(unsigned mask, int notify) __asm__("FUN_08fdb324");
};

class CDatabaseStartupClient : public CDatabaseStartupClientService, public CServiceListener {
public:
    CDatabaseStartupClient(const char *name);
    virtual ~CDatabaseStartupClient();
    void connect(unsigned mask, int notify) __asm__("FUN_08f59d08");
};

class CPersistenceClient : public CPersistenceClientService, public CServiceListener {
public:
    CPersistenceClient(const char *name);
    virtual ~CPersistenceClient();
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void start(unsigned milliseconds, int once) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");

private:
    int m_0[4];
};

class CProfileManagerJob {
public:
    virtual void run();
};

class CDatabaseStartupJob : public CProfileManagerJob {
public:
    CDatabaseStartupJob(CProfileManagerPresCtrl *presCtrl);

private:
    int m_4[2];
};

class CProfileManagerJobQueue {
public:
    CProfileManagerJobQueue();
    ~CProfileManagerJobQueue();
    void add(CProfileManagerJob *job) __asm__("FUN_08883278");

private:
    int m_0[9];
};

CHBDmsSqlClient *connectDms(const CHBString &name) __asm__("FUN_08f5b488");

class CDmsClient {
public:
    virtual void c0();
    virtual void c1();
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual void c5();
    virtual void c6();
    virtual void c7();
    virtual void c8();
    virtual void c9();
    virtual void c10();
    virtual void disconnect(int a, int b);
};

class CProfileManagerPresCtrl : public CPresCtrl,
                                public CProfMgrServiceStub,
                                public CProfMgrPhoneStub,
                                public CProfMgrDatabaseStub,
                                public CProfMgrHeadsetStub,
                                public CProfMgrStateStub,
                                public CHBDmsSqlClientListener,
                                public CTelephonyClient,
                                public CObjectAccessClient,
                                public CDatabaseStartupClient,
                                public CPersistenceClient,
                                public CHBTimerListener {
public:
    typedef void (CProfileManagerPresCtrl::*Callback)();

    CProfileManagerPresCtrl();
    virtual ~CProfileManagerPresCtrl();
    virtual void valuesChanged(CHBDmsSqlView *view);

private:
    CHBTimer *m_startupTimer;
    Callback m_afterAllProfiles;
    Callback m_afterTopDestSize;
    Callback m_afterTidyOutStorages;
    CHBDmsSqlClient *m_dms;
    CHBDmsSqlView *m_transaction;
    CHBDmsSqlView *m_versionView;
    CHBDmsSqlView *m_deviceView;
    CHBDmsSqlView *m_meStorageView;
    CHBDmsSqlView *m_simStorageView;
    CHBDmsSqlView *m_profilesView;
    CHBDmsSqlView *m_pinView;
    CHBDmsSqlView *m_profileSizeView;
    CHBDmsSqlView *m_profileIdentView;
    CHBDmsSqlView *m_hashcodeView;
    CHBDmsSqlView *m_phoneEntryCountView;
    CHBDmsSqlView *m_devicePidsView;
    CHBDmsSqlView *m_entryCountView;
    CHBDmsSqlView *m_topDestCountView;
    CHBDmsSqlView *m_entryMeterView;
    CHBList<CProfileInfo> m_profileInfos;
    CHBList<CProfileIdent> m_idents;
    int m_pinIndex;
    unsigned m_profileId;
    unsigned m_previousProfileId;
    CHBString m_previousName;
    int m_downloadToProfile;
    int m_meDevicePid;
    int m_simDevicePid;
    unsigned m_meStorageId;
    unsigned m_oldMeStorageId;
    unsigned m_simStorageId;
    unsigned m_oldSimStorageId;
    unsigned m_locStorageId;
    CHBString m_meIdent;
    CHBString m_simIdent;
    CHBString m_name;
    CHBString m_newMeIdent;
    CHBString m_newSimIdent;
    CHBString m_newName;
    CProfileManagerCommandHandler *m_handler;
    int m_openProfileDeleted;
    CHBList<int> m_profilesToDelete;
    int m_attachRequest;
    int m_closeRequest;
    int m_connectPending;
    int m_firstAccess;
    int m_startupFinished;
    int m_removeDatabase;
    int m_downloadError;
    CHBList<int> m_devicePids;
    int m_newDataLoaded;
    CHBString m_meHashcode;
    CHBString m_simHashcode;
    CHBString m_oldMeHashcode;
    CHBString m_oldSimHashcode;
    Callback m_afterHashcode;
    Callback m_afterSetLocale;
    Callback m_afterDevicePidsDeleted;
    Callback m_afterSetName;
    CHBString m_locale;
    CProfileManagerJobQueue m_jobs;
    int m_startAttempts;
    int m_newDevicePending;
};

CProfileManagerPresCtrl::CProfileManagerPresCtrl()
    : CTelephonyClient(s_0968b2a8),
      CObjectAccessClient(s_0968b2bc),
      CDatabaseStartupClient(s_0968b2cc),
      CPersistenceClient(s_0968b2d8),
      m_startupTimer(0),
      m_afterAllProfiles(0),
      m_afterTopDestSize(0),
      m_afterTidyOutStorages(0),
      m_dms(connectDms(s_0968b2cc)),
      m_transaction(0),
      m_deviceView(0),
      m_meStorageView(0),
      m_simStorageView(0),
      m_profilesView(0),
      m_pinView(0),
      m_profileSizeView(0),
      m_profileIdentView(0),
      m_hashcodeView(0),
      m_phoneEntryCountView(0),
      m_devicePidsView(0),
      m_entryCountView(0),
      m_topDestCountView(0),
      m_entryMeterView(0),
      m_profileInfos(5),
      m_idents(5),
      m_profileId(1),
      m_previousProfileId(1),
      m_downloadToProfile(0),
      m_handler(0),
      m_openProfileDeleted(0),
      m_profilesToDelete(5),
      m_attachRequest(0),
      m_closeRequest(0),
      m_connectPending(0),
      m_firstAccess(1),
      m_startupFinished(0),
      m_devicePids(2),
      m_afterHashcode(0),
      m_afterSetLocale(0),
      m_afterDevicePidsDeleted(0),
      m_afterSetName(0),
      m_startAttempts(0),
      m_newDevicePending(0)
{
    CHBTrace trace(&traceCtor);
    m_startupTimer = new CHBTimer(this);
    m_startupTimer->start(300000, 1);
    m_handler = new CProfileManagerCommandHandler(this);
    CDatabaseStartupClient::connect(0xc0000000, 1);
    CTelephonyClient::connect(0xc0000000, 1);
    CTelephonyClient::connect(0x80000002, 1);
    CObjectAccessClient::connect(0xc0000000, 1);
    setActiveStorage(1);
    setDatabaseReady(0);
    setDownloadState(1);
    setMaximumLocalEntries(100);
    setMaximumPhoneEntries(2000);
    setMaximumTopDestEntries(30);
    setMaximumCacheSize(5000);
    setPhoneReady(0);
    m_jobs.add(new CDatabaseStartupJob(this));
}

CProfileManagerPresCtrl::~CProfileManagerPresCtrl()
{
    if (m_dms != 0) {
        ((CDmsClient *)m_dms)->disconnect(0, 0);
        m_dms = 0;
    }
    if (m_transaction != 0) {
        m_transaction->release();
        m_transaction = 0;
    }
    if (m_deviceView != 0) {
        m_deviceView->release();
        m_deviceView = 0;
    }
    if (m_meStorageView != 0) {
        m_meStorageView->release();
        m_meStorageView = 0;
    }
    if (m_simStorageView != 0) {
        m_simStorageView->release();
        m_simStorageView = 0;
    }
    if (m_profilesView != 0) {
        m_profilesView->release();
        m_profilesView = 0;
    }
    if (m_pinView != 0) {
        m_pinView->release();
        m_pinView = 0;
    }
    if (m_handler != 0)
        operator delete(m_handler);
    m_startupTimer->stop();
    delete m_startupTimer;
    m_startupTimer = 0;
}
