/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceMountpoint __asm__("d_09cdc73c");
extern const char textTrue[] __asm__("s_0951d280");
extern const char textFalse[] __asm__("s_0951d288");
extern const char msgMountpoint[] __asm__("s_0951d290");
extern const char msgDevice[] __asm__("s_0951d2ac");

struct CMediaMountpoint {
    int equals(const CMediaMountpoint &other) const __asm__("FUN_08467964");
    int matches(const CHBString &name) const __asm__("FUN_08467a38");

    int m_type;
    CHBString m_name;
    CHBString m_device;
    CHBString m_mountpoint;
    int m_flags;
};

struct CMediaState {
    int equals(const CMediaState &state) const __asm__("FUN_08469b04");

    int m_device;
    int m_medium;
    int m_state;
};

int equalMountpoints(const CMediaMountpoint *a, const CMediaMountpoint *b, int n) __asm__("FUN_08467f24");
int equalStates(const CMediaState *a, const CMediaState *b, int n) __asm__("FUN_08467fc8");

static inline void traceComparison(CHBTrace &trace, const char *message, bool same, const CHBString &own,
                                   const CHBString &other)
{
    trace.info(message, same ? textTrue : textFalse, own.c_str(), other.c_str());
}

int CMediaMountpoint::equals(const CMediaMountpoint &other) const
{
    CHBTrace trace(&traceMountpoint);
    bool sameName = m_name == other.m_name;
    bool sameMountpoint = m_mountpoint == other.m_mountpoint;
    bool sameDevice = m_device == other.m_device;
    traceComparison(trace, msgMountpoint, sameMountpoint, m_mountpoint, other.m_mountpoint);
    traceComparison(trace, msgDevice, sameDevice, m_device, other.m_device);
    bool same = sameName && sameMountpoint && sameDevice;
    return same;
}

int CMediaMountpoint::matches(const CHBString &name) const
{
    CHBTrace trace(&traceMountpoint);
    bool sameName = m_name == name.c_str();
    bool sameMountpoint = m_mountpoint == name.c_str();
    bool sameDevice = m_device == name.c_str();
    traceComparison(trace, msgMountpoint, sameMountpoint, m_mountpoint, name);
    traceComparison(trace, msgDevice, sameDevice, m_device, name);
    bool same = sameName || sameMountpoint || sameDevice;
    return same;
}

int equalMountpoints(const CMediaMountpoint *a, const CMediaMountpoint *b, int n)
{
    int equal = a == b;
    if (!equal) {
        int valid = (a != 0) & (b != 0);
        if (valid) {
            if (n >= 0) {
                equal = 1;
                if (n-- > 0) {
                    do {
                        equal &= -(a[n].equals(b[n]) != 0);
                    } while (n-- > 0 && equal);
                }
            }
        }
    }
    return equal;
}

int equalStates(const CMediaState *a, const CMediaState *b, int n)
{
    int equal = a == b;
    if (!equal) {
        int valid = (a != 0) & (b != 0);
        if (valid) {
            if (n >= 0) {
                equal = 1;
                if (n-- > 0) {
                    do {
                        equal &= -(a[n].equals(b[n]) != 0);
                    } while (n-- > 0 && equal);
                }
            }
        }
    }
    return equal;
}
