/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN26CSPHTelephonyCallListsStubC2Ev=0x09141f78 _ZTV22CCallListsDataListener=0x09930108 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN19CObjectAccessClientC2EPKc=0x08fdb13c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN14CCallListQueueC1Ei=0x08988ff8 _ZN16CCallListRequestC1Ei=0x08989028 _ZN14CCallListIndexC1Ev=0x084be93c _ZN15CCallListCursorC1Ev=0x08988890 _ZTV23CTelephonyCallListsImpl=0x096fcd40 _ZN23CTelephonyCallListsImplC1EP15CTelephonyPhone=0x08989b64 _Znwj=0x0807e738 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceConstructor __asm__("d_09d06ba0");
extern const char objectAccessName[] __asm__("s_096fd548");
extern const char databaseName[] __asm__("s_096fd55c");
extern const char noDmsFacade[] __asm__("s_096fd568");
extern const char sourceFile[] __asm__("s_096fd138");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CTelephonyPhone;
class CDmsFacade;
CDmsFacade *openDmsFacade(const CHBString &name) __asm__("FUN_08f5b488");

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void processTimerEvent(const void *event);

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);

private:
    int m_0[4];
};

class CCallListData {
public:
    void clear() __asm__("FUN_08989b28");

private:
    int m_0[9];
};

class CSPHTelephonyCallListsStub {
public:
    CSPHTelephonyCallListsStub();
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();

    void notify(unsigned id) __asm__("FUN_091420a4");
    void updateState(const int &state) __asm__("FUN_09142424");
    void updateAvailable(const int &available) __asm__("FUN_091423e8");
    void updateCount(int count) __asm__("FUN_091423b0");

    int m_4[27];
    CCallListData m_missed;
    CCallListData m_receivedCalls;
    CCallListData m_dialled;
    CCallListData m_combined;
    CCallListData m_emergency;
    CCallListData m_last;
    int m_328[11];
};

class CCallListsDataListener {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
};

class CObjectAccessBase {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();

private:
    int m_4[3];
};

class CObjectAccessNotifier {
public:
    virtual void vf0();

private:
    int m_4[2];
};

class CObjectAccessClient : public CObjectAccessBase, public CObjectAccessNotifier {
public:
    CObjectAccessClient(const char *name);
    void subscribe(unsigned id, int on) __asm__("FUN_08fdb324");
};

class CCallListQueue {
public:
    CCallListQueue(int size);

private:
    int m_0[4];
};

class CCallListRequest {
public:
    CCallListRequest(int size);

private:
    int m_0[5];
};

class CCallListIndex {
public:
    CCallListIndex();

private:
    int m_0[4];
};

class CCallListCursor {
public:
    CCallListCursor();

private:
    int m_0[5];
};

class CTelephonyCallListsImpl : public CSPHTelephonyCallListsStub,
                                public CCallListsDataListener,
                                public CHBTimerListener,
                                public CObjectAccessClient {
public:
    CTelephonyCallListsImpl(CTelephonyPhone *phone);
    virtual void onPhoneReady();

private:
    CTelephonyPhone *m_phone;
    CDmsFacade *m_dms;
    int m_pending;
    int m_state;
    int m_requested;
    int m_received;
    CCallListQueue m_queue;
    CCallListRequest m_request;
    int m_retries;
    CHBTimer *m_timer;
    CCallListIndex m_index;
    int m_position;
    CCallListCursor m_cursor;
    int m_count;
};

CTelephonyCallListsImpl::CTelephonyCallListsImpl(CTelephonyPhone *phone)
    : CObjectAccessClient(objectAccessName),
      m_phone(phone),
      m_dms(openDmsFacade(databaseName)),
      m_pending(0),
      m_state(3),
      m_requested(0),
      m_received(0),
      m_queue(3),
      m_request(6),
      m_retries(0),
      m_timer(0),
      m_position(0),
      m_count(0)
{
    CHBTrace trace(&traceConstructor);
    if (!m_dms)
        trace.error(noDmsFacade);
    subscribe(0xc0000000, 1);
    updateState(0);
    updateAvailable(1);
    m_missed.clear();
    notify(0xc0000001);
    m_receivedCalls.clear();
    notify(0xc0000002);
    m_dialled.clear();
    notify(0xc0000003);
    m_combined.clear();
    notify(0xc0000004);
    m_emergency.clear();
    notify(0xc0000006);
    m_last.clear();
    notify(0xc0000005);
    updateCount(0);
    m_timer = new CHBTimer(this);
    if (!m_timer)
        hbAssertFailed(163, sourceFile);
}
