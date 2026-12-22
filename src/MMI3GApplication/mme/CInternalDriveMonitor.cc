/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo checkInfo __asm__("d_09cf7768");
extern const char internalDriveText[] __asm__("d_095e60c0");

struct CMediumId {
    int m_0;
    int m_4;
};

struct CMediumEntry {
    int m_0[2];
    long long m_id;
    int m_type;
    int m_20[4];
    int m_state;
    int m_40[4];
};

class CMediumEntries {
public:
    int count() const { return m_count; }
    CMediumEntry &operator[](int index) __asm__("FUN_0876e604");

private:
    int m_count;
    int m_4[115];
};

struct CDriveStatus {
    int m_0;
    int m_4;
};

class CInternalDriveMonitor {
public:
    void mediumReady(const long long &id) __asm__("FUN_0876e63c");

private:
    void setMediumStatus(CMediumEntry &entry, int status) __asm__("FUN_0876d644");
    void traceStatus(int status, int previous, const char *drive) __asm__("FUN_0876d9ac");
    void notify(int attribute) __asm__("FUN_0918cf44");

    int m_0[27];
    CMediumEntries m_108;
    CDriveStatus m_572;
};

void CInternalDriveMonitor::mediumReady(const long long &id)
{
    CHBTrace trace(&checkInfo);
    for (int i = 0; i < m_108.count(); i++) {
        CMediumEntry &entry = m_108[i];
        if (entry.m_id == id && entry.m_state == 2 && (entry.m_type == 2 || entry.m_type == 3)) {
            int status = m_572.m_4 | 4;
            setMediumStatus(entry, status);
            traceStatus(status, m_572.m_4, internalDriveText);
            m_572.m_4 = status;
            notify(0xc0000000);
        }
    }
}
