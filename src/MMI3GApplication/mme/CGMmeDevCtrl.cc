/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN14CDmsStringListC1Ev=0x080642b0 _ZN14CDmsStringListD1Ev=0x0804d4b0 d_09a31390=0x09a31390 memset=0x0804b7cc _ZN20CGMmeZoneEventThreadC1EP12CGMmeDevCtrlPK9CHBStringS4_=0x083ffec0 _ZN20CGMmeZoneEventThreadD1Ev=0x083fff74 */
#include "CHBTrace.h"
#include "CDMSFacade.h"
#include "CGMmeExploreImpl.h"
#include "CGMmeDvdImpl.h"

extern const CHBTraceInfo traceDmsUpdateTables __asm__("d_09d775e8");
extern const CHBTraceInfo traceZone __asm__("d_09cdabd8");
extern const CHBString dmsServiceName __asm__("d_09d76acc");
extern const CHBString tbl_a60 __asm__("d_09d76a60");
extern const CHBString tbl_ab4 __asm__("d_09d76ab4");
extern const CHBString tbl_ac0 __asm__("d_09d76ac0");
extern const CHBString tbl_a5c __asm__("d_09d76a5c");
extern const CHBString tbl_a9c __asm__("d_09d76a9c");
extern const CHBString tbl_a98 __asm__("d_09d76a98");
extern const char msgUpdatingTables[] __asm__("s_0994311c");
extern const char msgTableItem[] __asm__("s_09943130");
extern const char msgNotifyEvent[] __asm__("s_09501da8");
extern const char s_worker[] __asm__("s_09501dec");
extern const char msgReadyState[] __asm__("s_09501e04");
extern const int g_timeout __asm__("d_09942dec");

CDmsAdminService *getDmsAdminService(const CHBString &name) __asm__("FUN_08f5b488");
const char *readyStateName(int state) __asm__("FUN_08f75968");
const char *eventTypeName(int type) __asm__("FUN_08f9c55c");
extern "C" void *memset(void *dst, int c, unsigned n);
int cancelThread(unsigned short tid) __asm__("FUN_080836a4");
struct CGMmeDevCtrl;

struct CThreadArgs {
    CGMmeDevCtrl *m_self;
    const CHBString *m_path;
    const CHBString *m_name;
};

class CGMmeZoneEventThread {
public:
    CGMmeZoneEventThread(CGMmeDevCtrl *owner, const CHBString *path, const CHBString *name);
    ~CGMmeZoneEventThread();

private:
    char m_data[240];
};

void devCtrlThread(CThreadArgs *args, void *thread) __asm__("FUN_083f04c8");
short createThread(void (*entry)(CThreadArgs *, void *), void *arg, const char *tag) __asm__("FUN_080834e8");
void runThread(void *thread, CGMmeZoneEventThread *worker) __asm__("FUN_08083618");
extern const char s_devCtrlQueue[] __asm__("s_09501d9c");

struct CMsgQueue {
    void send(const int *value) __asm__("FUN_08452d2c");
    void release() __asm__("FUN_08452c94");
};
CMsgQueue *findMsgQueue(const char *name) __asm__("FUN_08452c68");

void CDmsNotifier::notifyTablesChanged(const CDmsStringList &tables)
{
    CHBTrace trace(&traceDmsUpdateTables);
    if (m_service == 0)
        m_service = getDmsAdminService(dmsServiceName);
    trace.info(msgUpdatingTables);
    for (int i = 0; i < tables.count(); i++)
        trace.info(msgTableItem, tables[i].c_str());
    m_service->updateTables(tables, 3, CHBString(), 0, 0);
    m_service->updateTables(tables, 4, CHBString(), 0, 0);
}

struct CGMmeDmsUpdater {
    char m_pad0[12];
    CDmsNotifier m_notifier;
    void onEvent22(const CEventPayload &p) __asm__("FUN_083ffa04");
    void notifyEvent(const CGMmeZoneNotifyEvent *ev) __asm__("FUN_083ffa74");
};

void CGMmeDmsUpdater::onEvent22(const CEventPayload &p)
{
    CDmsStringList tables;
    switch ((unsigned)p.m_data) {
    case 2:
    case 8:
    case 10:
    case 11:
    case 14:
        tables.append(tbl_a98);
        break;
    }
    if (tables.count() > 0)
        m_notifier.notifyTablesChanged(tables);
}

void CGMmeDmsUpdater::notifyEvent(const CGMmeZoneNotifyEvent *ev)
{
    CDmsStringList tables;
    switch (ev->payload().type()) {
    case 12:
    case 16:
        tables.append(tbl_a60);
        break;
    case 37:
        tables.append(tbl_ab4);
        tables.append(tbl_ac0);
        break;
    case 2:
        tables.append(tbl_a5c);
        tables.append(tbl_ab4);
        break;
    case 10:
        tables.append(tbl_a9c);
        tables.append(tbl_ab4);
        break;
    case 5:
    case 9:
    case 45:
        tables.append(tbl_ab4);
        break;
    case 42:
    case 43:
    case 44:
        tables.append(tbl_a9c);
        break;
    case 41:
        tables.append(tbl_a5c);
        break;
    case 22:
        onEvent22(ev->payload());
        break;
    }
    if (tables.count() > 0)
        m_notifier.notifyTablesChanged(tables);
}

struct CSubObj {
    void init() __asm__("FUN_083fa000");
    void onNotify_b0(const CGMmeZoneNotifyEvent *ev) __asm__("FUN_083fa7c8");
    void onNotify_718(const CGMmeZoneNotifyEvent *ev) __asm__("FUN_083f0664");
};

struct CZoneCfg {
    int m_0;
    CHBString m_path;
};

struct CStateData {
    char m_pad0[100];
    int m_state;
    char m_pad68[156 - 104];
    int m_kind;
};

struct CReadyStateMsg {
    char m_pad0[28];
    unsigned int m_id;
};

struct CMmeConn {
    int m_pad[4];
    int m_open;
    int open(int flags) __asm__("FUN_08f9c418");
    int close() __asm__("FUN_08f95b50");
    int isOpen() const { return m_open; }
};

void implInit(void *impl) __asm__("FUN_083ff8bc");

struct CTimer {
    void stop() __asm__("FUN_08094a38");
    void start(int ms, int once) __asm__("FUN_08094afc");
};

struct CGMmeDevCtrl {
    void fn_f9f4(int x) __asm__("FUN_083ef9f4");
    void fn_facc() __asm__("FUN_083efacc");
    void fn_fa64() __asm__("FUN_083efa64");
    void fn_fb2c() __asm__("FUN_083efb2c");
    void fn_030c() __asm__("FUN_083f030c");
    short startThread(const CHBString &path, const CHBString &name, const char *tag) __asm__("FUN_083f0234");
    void notifyEvent(const CGMmeZoneNotifyEvent *ev) __asm__("FUN_083efb7c");
    void startWorker() __asm__("FUN_083f0284");
    void onReadyState(const CReadyStateMsg *msg) __asm__("FUN_083f0380");

    char m_pad0[0x40];
    struct {
        int m_0;
        CStateData *m_data;
        CZoneCfg *m_cfg;
        CHBString m_name;
    } m_40;
    CMmeConn m_conn;
    char m_pad54[0x9c - 0x50 - sizeof(CMmeConn)];
    CGMmeDmsUpdater m_dmsUpdater;
    char m_pad_b0[0xb0 - 0x9c - sizeof(CGMmeDmsUpdater)];
    CSubObj m_sub_b0;
    char m_pad_504[0x504 - 0xb0 - sizeof(CSubObj)];
    CGMmeExploreImpl m_explore;
    char m_pad_5ac[0x5ac - 0x504 - sizeof(CGMmeExploreImpl)];
    CGMmeDvdImpl m_dvd;
    char m_pad_718[0x718 - 0x5ac - sizeof(CGMmeDvdImpl)];
    CSubObj m_sub_718;
    char m_pad_7fc[0x7fc - 0x718 - sizeof(CSubObj)];
    struct {
        int m_pad[6];
        short m_tid;
        short m_pad1a;
        int m_readyState;
        CTimer m_timer;
        int m_pad2[3];
        int m_flag30;
        int m_flag34;
    } m_7fc;
};

void devCtrlThread(CThreadArgs *args, void *thread)
{
    CGMmeZoneEventThread worker(args->m_self, args->m_path, args->m_name);
    runThread(thread, &worker);
}

void CGMmeDevCtrl::fn_fa64()
{
    cancelThread(m_7fc.m_tid);
    m_7fc.m_tid = 0x7fff;
    if (m_conn.isOpen() != 0) {
        m_conn.close();
        fn_f9f4(0);
    } else {
        m_7fc.m_timer.stop();
    }
}

void CGMmeDevCtrl::fn_fb2c()
{
    CMsgQueue *q = findMsgQueue(s_devCtrlQueue);
    if (q != 0) {
        int value = 1;
        q->send(&value);
        q->release();
    }
}

void CGMmeDevCtrl::notifyEvent(const CGMmeZoneNotifyEvent *ev)
{
    CHBTrace trace(&traceZone);
    const CEventPayload &p = ev->payload();
    trace.info(msgNotifyEvent, m_40.m_name.c_str(), eventTypeName(p.type()), p.type(),
               (unsigned)(p.data() >> 32), (unsigned)p.data(), p.data());
    switch (p.type()) {
    case 1000:
        if (p.data() != 0) {
            fn_f9f4(1);
            m_7fc.m_flag34 = 0;
        } else if (m_7fc.m_readyState == 4 || m_7fc.m_readyState == 5) {
            fn_facc();
        } else if (m_7fc.m_flag34 == 0) {
            fn_fa64();
        }
        break;
    case 1001:
        fn_fb2c();
        break;
    default:
        m_sub_b0.onNotify_b0(ev);
        m_explore.notifyEvent(ev);
        m_dvd.notifyEvent(ev);
        m_sub_718.onNotify_718(ev);
        if (m_7fc.m_readyState == 2 || m_7fc.m_readyState == 3)
            m_dmsUpdater.notifyEvent(ev);
        break;
    }
}

short CGMmeDevCtrl::startThread(const CHBString &path, const CHBString &name, const char *tag)
{
    CThreadArgs args;
    memset(&args, 0, sizeof args);
    args.m_self = this;
    args.m_path = &path;
    args.m_name = &name;
    return createThread(devCtrlThread, &args, tag);
}

void CGMmeDevCtrl::startWorker()
{
    if (m_conn.open(0) == 0) {
        CHBString path(m_40.m_cfg->m_path.c_str());
        m_7fc.m_tid = startThread(path, m_40.m_name, s_worker);
    } else {
        m_7fc.m_timer.start(g_timeout, 1);
    }
}

void CGMmeDevCtrl::fn_030c()
{
    m_sub_b0.init();
    implInit(&m_explore);
    implInit(&m_dvd);
    implInit(&m_sub_718);
    implInit(&m_dmsUpdater);
    startWorker();
    m_7fc.m_flag30 = 1;
}

void CGMmeDevCtrl::onReadyState(const CReadyStateMsg *msg)
{
    CHBTrace trace(&traceZone);
    if (msg->m_id == 0xc0000001u) {
        CStateData *d = m_40.m_data;
        int kind = d->m_kind;
        const int &state = d->m_state;
        if (kind == 2) {
            trace.info(msgReadyState, m_40.m_name.c_str(), readyStateName(m_7fc.m_readyState),
                       readyStateName(state));
            switch (state) {
            case 1:
            case 2:
            case 3:
                if (m_7fc.m_readyState == 0) {
                    if (m_7fc.m_flag30 == 0) {
                        fn_030c();
                    } else {
                        if (m_conn.isOpen() != 0) {
                            fn_fa64();
                            m_7fc.m_flag34 = 1;
                        }
                        startWorker();
                    }
                }
                break;
            case 4:
                fn_facc();
                break;
            case 8:
                fn_fa64();
                break;
            }
            m_7fc.m_readyState = state;
        }
    }
}
