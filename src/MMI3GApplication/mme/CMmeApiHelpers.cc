/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 __get_errno_ptr=0x0804acc0 _ZN13CMmeApiEventsD1Ev=0x08f9cd48 _ZN8CMmeApiHD0Ev=0x08f95c04 _ZN8CMmeApiHD1Ev=0x08f95c60 _ZTV8CMmeApiH=0x09943170 */
#pragma interface
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceMmeEvent __asm__("d_09d776a8");
extern const char msgWaitEvent[] __asm__("s_09943244");
extern const char pmLib[] __asm__("s_0994326c");
extern const char pmBrowse[] __asm__("s_09943280");
extern const char pmUnk[] __asm__("s_09943290");
extern const char cmPrio[] __asm__("s_099432a0");
extern const char cmBkg[] __asm__("s_099432c4");
extern const char cmFg[] __asm__("s_099432e0");
extern const char cmUnk[] __asm__("s_09943300");
extern const char mf0[] __asm__("s_0994331c");
extern const char mf1[] __asm__("s_09943330");
extern const char mf2[] __asm__("s_09943344");
extern const char mf3[] __asm__("s_0994335c");
extern const char mf4[] __asm__("s_09943370");
extern const char mf5[] __asm__("s_09943384");
extern const char mf6[] __asm__("s_09943398");
extern const char mf16[] __asm__("s_099433b0");
extern const char mfUnk[] __asm__("s_099433cc");

extern "C" int *__get_errno_ptr() __attribute__((const));
int TimerTimeout(int id, int flags, const void *notify, const unsigned long long *ntime, unsigned long long *otime) __asm__("FUN_0804d0bc");
int MsgReceivePulse(int chid, void *pulse, int bytes, void *info) __asm__("FUN_0804b5f0");
struct mme_hdl_t;
int mme_isconnected(mme_hdl_t *hdl) __asm__("FUN_093bf5e0");

const char *trkModeName(int mode) __asm__("FUN_08f95d3c");
const char *copyModeName(int mode) __asm__("FUN_08f95d98");
const char *metaFieldName(int id) __asm__("FUN_08f95dd8");

const char *trkModeName(int mode)
{
    if (mode == 0)
        return pmLib;
    if (mode == 1)
        return pmBrowse;
    return pmUnk;
}

const char *copyModeName(int mode)
{
    switch (mode) {
    case 0:
        return cmBkg;
    case 1:
        return cmPrio;
    case 2:
        return cmFg;
    default:
        return cmUnk;
    }
}

const char *metaFieldName(int id)
{
    switch (id) {
    case 0:
        return mf0;
    case 1:
        return mf1;
    case 2:
        return mf2;
    case 3:
        return mf3;
    case 4:
        return mf4;
    case 5:
        return mf5;
    case 6:
        return mf6;
    case 16:
        return mf16;
    default:
        return mfUnk;
    }
}

struct CMmeApiEvents {
    ~CMmeApiEvents();
    int wait(int timeout) __asm__("FUN_08f9ce14");

    void *m_vptr;
    int m_chid;
    int m_coid;
    int m_ev[4];
};

int CMmeApiEvents::wait(int timeout)
{
    int result = 2;
    int pulse[4];
    int sigev[4];
    sigev[0] = 5;
    if (timeout > 0) {
        unsigned long long ns = (unsigned long long)(unsigned)timeout * 1000000ULL;
        TimerTimeout(2, 32, sigev, &ns, 0);
    }
    if (MsgReceivePulse(m_chid, pulse, 16, 0) == 0) {
        result = 0;
    } else if (*__get_errno_ptr() == 260) {
        result = 1;
    }
    return result;
}

class CMmeApiH {
public:
    virtual ~CMmeApiH();
    int disconnect() __asm__("FUN_08f95b50");
    void setApiTimeout(int timeout) __asm__("FUN_08f95e5c");
    int mapError(int error) __asm__("FUN_08f95fac");
    int waitForEvent(int timeout) __asm__("FUN_08f95cb4");
    int checkConnection() __asm__("FUN_08f9c390");

    CHBString m_path;
    CHBString m_name;
    mme_hdl_t *m_hdl;
    int m_connected;
    int m_flags;
    CMmeApiEvents m_events;
    unsigned m_timeout;
    unsigned m_38;
    int m_busy;
    const char *m_call;
};

CMmeApiH::~CMmeApiH()
{
    if (m_connected)
        disconnect();
    m_hdl = 0;
}

int CMmeApiH::waitForEvent(int timeout)
{
    int result = 1;
    CHBTrace trace(&traceMmeEvent);
    if (m_connected) {
        if (m_flags) {
            trace.info(msgWaitEvent, m_name.c_str());
            int r = m_events.wait(timeout);
            if (r == 0)
                result = 0;
            else if (r == 1)
                result = 2;
        } else {
            result = 3;
        }
    } else {
        result = 4;
    }
    return result;
}

int CMmeApiH::checkConnection()
{
    setApiTimeout(m_timeout);
    if (mme_isconnected(m_hdl) != -1)
        return 0;
    int r = mapError(*__get_errno_ptr());
    if (r != 2)
        r = 4;
    return r;
}
