/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo syncFlagsInfo __asm__("d_09cf7780");
extern const char msgSyncFlags[] __asm__("s_095e6430");

struct CPMedia {
    long long m_msid;
    long long m_fid;
    int m_type;
    CHBString m_name;
    CHBString m_path;
    int m_flags;
    int m_slotFlags;
    int m_slottype;
    int m_storage;
    int m_mediatype;
    int m_controller;
    int m_52;
};

class CPMediaEntries {
public:
    int count() const { return m_count; }
    CPMedia &operator[](int index) __asm__("FUN_0876e604");

private:
    int m_count;
    int m_4[115];
};

struct CPSyncState {
    long long m_fid;
    unsigned m_flags;
    int m_12[2];
};

class CPSyncStates {
public:
    int count() const { return m_count; }
    CPSyncState &operator[](int index) __asm__("FUN_0876f000");

private:
    int m_count;
};

class CPMediaSync {
public:
    CPSyncStates &states() __asm__("FUN_0876d4b4");

private:
    int m_0;
};

class CPMediaList {
public:
    void updateSyncFlags(CPMediaEntries &entries) __asm__("FUN_0876f038");

private:
    int m_0[166];
    CPMediaSync m_664;
};

void CPMediaList::updateSyncFlags(CPMediaEntries &entries)
{
    CHBTrace trace(&syncFlagsInfo);
    CPSyncStates &states = m_664.states();
    for (int i = 0; i < entries.count(); i++) {
        CPMedia &media = entries[i];
        int internal = media.m_controller == 0 || media.m_controller == 2;
        if (internal || media.m_mediatype == 2) {
            for (int j = 0; j < states.count(); j++) {
                if (states[j].m_fid == media.m_fid) {
                    if (states[j].m_flags & 1)
                        media.m_flags |= 4;
                    if ((states[j].m_flags >> 3) & 1)
                        media.m_flags |= 8;
                    trace.info(msgSyncFlags, media.m_fid, media.m_flags);
                    break;
                }
            }
        }
    }
}
