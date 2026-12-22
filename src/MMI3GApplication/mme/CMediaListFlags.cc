/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */

#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo flagsInfo __asm__("d_09cf77ec");
extern const CHBTraceInfo selectInfo __asm__("d_09cf77b0");
extern const char oldFlags[] __asm__("d_095e5da4");
extern const char newFlags[] __asm__("d_095e5dc4");

struct CMediaEntry {
    int m_0[2];
    unsigned m_8;
    int m_12[2];
    int m_20;
};

class CMediaEntryList {
public:
    CMediaEntry &operator[](int index) __asm__("FUN_0876eb7c");
    int size() const { return m_0; }

private:
    int m_0;
};

class CMediaList {
public:
    void traceFlags(int current, int previous, const char *name) __asm__("FUN_0876d9ac");
    void setBlocked(int blocked) __asm__("FUN_0876ecf4");

private:
    CHBString flagNames(int flags) __asm__("FUN_0876d8c8");
    void notify(unsigned property) __asm__("FUN_0918cf44");

    char m_0[176];
    CMediaEntryList m_176;
};

void CMediaList::traceFlags(int current, int previous, const char *name)
{
    CHBTrace trace(&flagsInfo);
    if (previous != current) {
        trace.info(oldFlags, name, flagNames(previous).c_str());
        trace.info(newFlags, name, flagNames(current).c_str());
    }
}

void CMediaList::setBlocked(int blocked)
{
    CHBTrace trace(&selectInfo);
    CMediaEntryList &entries = m_176;
    for (int i = 0; i < entries.size(); i++) {
        CMediaEntry &entry = entries[i];
        switch (entry.m_8) {
        case 0:
        case 2:
        case 3:
            if (blocked)
                entry.m_20 |= 8;
            else
                entry.m_20 &= ~8;
            break;
        }
    }
    notify(0xc0000002);
}
