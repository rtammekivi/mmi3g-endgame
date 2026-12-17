/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9LastMode7C1ERKS_=0x087b3290 _ZN9LastMode7D1Ev=0x087b2b70 */
#include "CHBString.h"
#include "CHBTrace.h"

struct LastMode7 {
    long long m_device;
    long long m_msid;
    long long m_time;
    long long m_entry;
    long long m_trkSessId;
    int m_browseMode;
    int m_entriesCount;
    int m_contentFilter;
    int m_startup;
    CHBString m_fileName;
    CHBString m_sn;
    char m_64[40];

    LastMode7(const LastMode7 &o);
    ~LastMode7();
};

struct LastMode7List {
    int m_count;
    LastMode7 *at(int i) __asm__("FUN_087b2c68");
    void remove(int a, int b) __asm__("FUN_087b3400");
    void append(const LastMode7 &e) __asm__("FUN_087b3980");
};

extern const CHBTraceInfo t087b399c __asm__("d_09cf9ccc");
extern const char m087b399c[] __asm__("s_0960c914");
extern const char true087b399c[] __asm__("s_0960c56c");
extern const char false087b399c[] __asm__("s_0960c574");

class CPlayerLastModesMgr7 {
public:
    void storeLastMode(const LastMode7 &mode) __asm__("FUN_087b399c");
    void save() __asm__("FUN_087b338c");

private:
    char m_0[32];
    LastMode7List m_32;
};

void CPlayerLastModesMgr7::storeLastMode(const LastMode7 &mode)
{
    CHBTrace trace(&t087b399c);
    LastMode7 e(mode);
    for (int i = 0; i < m_32.m_count; i++) {
        LastMode7List *l = &m_32;
        if (l->at(i)->m_device == e.m_device)
            l->remove(i, i);
    }
    if (e.m_device != 0 && e.m_msid != 0) {
        e.m_startup = 0;
        m_32.append(e);
    }
    if (trace.isEnabled(64))
        trace.debug(m087b399c, e.m_device, e.m_msid, e.m_entry, e.m_fileName.c_str(), e.m_time,
                    e.m_contentFilter ? true087b399c : false087b399c, e.m_startup ? true087b399c : false087b399c,
                    e.m_browseMode, e.m_trkSessId, e.m_sn.c_str(), e.m_entriesCount);
    save();
}
