/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7SyncJobC1Ev=0x0879e9e4 _ZN7SyncJobD1Ev=0x0879ea1c */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo ti_fafc __asm__("d_09cf9464");
extern const char s_fafc[] __asm__("s_096014bc");
extern const CHBTraceInfo ti_fbb4 __asm__("d_09cf9470");
extern const char s_fbb4[] __asm__("s_096014e8");
extern const CHBTraceInfo ti_fc98 __asm__("d_09cf947c");
extern const char s_fc98[] __asm__("s_09601544");
extern const CHBString g_emptyStr __asm__("d_09a6b4c0");

struct SyncJob {
    SyncJob();
    ~SyncJob();
    int m_id;
    long long m_msid;
    int m_c;
    int m_10;
    int m_14;
    int m_18;
    CHBString m_path;
    int m_20;
    int m_pad[3];
};

struct SyncMach {
    int pad0[4];
    int m_nextId;
    int isBit3(const long long &msid) __asm__("FUN_0879ee9c");
    const char *stateName() __asm__("FUN_0879ea54");
    void enqueue(const SyncJob &j) __asm__("FUN_0879f468");
    void syncFile(const long long &msid, const CHBString &path) __asm__("FUN_0879fafc");
    void syncA(const long long &msid, int flags, int force) __asm__("FUN_0879fbb4");
    void syncB(const long long &msid, int flags, int force) __asm__("FUN_0879fc98");
};

void SyncMach::syncFile(const long long &msid, const CHBString &path)
{
    CHBTrace trace(&ti_fafc);
    SyncJob j;
    j.m_id = ++m_nextId;
    j.m_msid = msid;
    j.m_c = 0;
    j.m_10 = 0;
    j.m_14 = 0;
    j.m_18 = 1;
    j.m_path = path;
    j.m_20 = 0;
    trace.info(s_fafc, path.c_str(), msid);
    enqueue(j);
}

void SyncMach::syncA(const long long &msid, int flags, int force)
{
    CHBTrace trace(&ti_fbb4);
    if (!force && isBit3(msid)) {
        trace.info(s_fbb4, stateName(), msid);
        return;
    }
    SyncJob j;
    j.m_id = ++m_nextId;
    j.m_msid = msid;
    j.m_c = flags;
    j.m_10 = 0;
    j.m_14 = force;
    j.m_18 = 0;
    j.m_path = g_emptyStr;
    j.m_20 = 1;
    enqueue(j);
}

void SyncMach::syncB(const long long &msid, int flags, int force)
{
    CHBTrace trace(&ti_fc98);
    if (!force && isBit3(msid)) {
        trace.info(s_fc98, stateName(), msid);
        return;
    }
    SyncJob j;
    j.m_id = ++m_nextId;
    j.m_msid = msid;
    j.m_c = flags;
    j.m_10 = 0;
    j.m_14 = force;
    j.m_18 = 0;
    j.m_path = g_emptyStr;
    j.m_20 = 0;
    enqueue(j);
}
