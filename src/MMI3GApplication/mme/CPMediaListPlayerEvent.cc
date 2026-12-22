/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo playerInfo __asm__("d_09cf7774");
extern const char internalDriveText[] __asm__("s_095e60c0");
extern const char msgInvalidIndex[] __asm__("s_095e624c");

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

struct CDriveStatus {
    int m_0;
    unsigned m_flags;
};

struct CDriveSlots {
    int m_0[9];
    int m_internal;
    int m_external;
};

struct CPlayerEvent {
    int m_0[7];
    unsigned m_property;
};

class CPMediaList {
public:
    void onPlayerEvent(const CPlayerEvent &event) __asm__("FUN_0876eaac");

private:
    void setSlotFlags(CPMedia &media, unsigned flags) __asm__("FUN_0876d644");
    void traceFlags(unsigned current, unsigned previous, const char *drive) __asm__("FUN_0876d9ac");
    void notify(unsigned property) __asm__("FUN_0918cf44");

    int m_0[27];
    CPMediaEntries m_108;
    CDriveStatus m_572;
    int m_580[62];
    CDriveSlots m_828;
};

void CPMediaList::onPlayerEvent(const CPlayerEvent &event)
{
    CHBTrace trace(&playerInfo);
    if (event.m_property == 0xc0000008) {
        if ((m_572.m_flags >> 5) & 1) {
            CPMediaEntries &entries = m_108;
            if (m_828.m_internal >= 0 && m_828.m_internal < entries.count()) {
                unsigned flags = m_572.m_flags & ~32;
                traceFlags(flags, m_572.m_flags, internalDriveText);
                setSlotFlags(entries[m_828.m_internal], flags);
                m_572.m_flags = flags;
                notify(0xc0000000);
            } else {
                trace.warning(msgInvalidIndex);
            }
        }
    }
}
