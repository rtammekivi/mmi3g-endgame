/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo slotInfo __asm__("d_09cf7840");
extern const char msgUnknown[] __asm__("s_095e6468");
extern const char msgUnavailable[] __asm__("s_095e6498");
extern const char msgUnreadable[] __asm__("s_095e64cc");
extern const char msgNoDisc[] __asm__("s_095e6500");
extern const char msgChanged[] __asm__("s_095e6538");
extern const char externalDriveText[] __asm__("s_095e6570");
extern const char msgChangedEarly[] __asm__("s_095e6584");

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
    int m_4[117];
};

struct CDriveSlots {
    int m_0[9];
    int m_internal;
    int m_external;
};

class CSlotStates {
public:
    int count() const { return m_count; }
    const unsigned &operator[](int index) const __asm__("FUN_083c9e78");

private:
    int m_count;
};

class CExternalDrive {
public:
    const CSlotStates &slotStates() const { return m_156; }

private:
    int m_0[39];
    CSlotStates m_156;
};

class CPMediaList {
public:
    void updateExternalSlots(const CExternalDrive *drive) __asm__("FUN_0876f174");

private:
    void setSlotFlags(CPMedia &media, unsigned flags) __asm__("FUN_0876d644");
    void traceFlags(unsigned current, unsigned previous, const char *drive) __asm__("FUN_0876d9ac");
    void notify(unsigned property) __asm__("FUN_0918cf44");

    int m_0[27];
    CPMediaEntries m_108;
    unsigned m_580[62];
    CDriveSlots m_828;
};

void CPMediaList::updateExternalSlots(const CExternalDrive *drive)
{
    CHBTrace trace(&slotInfo);
    int changed = 0;
    const CSlotStates &states = drive->slotStates();
    for (int i = 0; i < states.count() && i <= 5; i++) {
        unsigned flags = m_580[i];
        switch (states[i]) {
        case 0:
            trace.info(msgUnknown);
            flags |= 2;
            break;
        case 2:
            flags &= ~22;
            break;
        case 3:
            trace.info(msgUnavailable);
            break;
        case 4:
            trace.info(msgUnreadable);
            flags |= 4;
            break;
        case 5:
            trace.info(msgNoDisc);
            flags |= 16;
            break;
        }
        if (flags != m_580[i]) {
            CPMediaEntries &entries = m_108;
            if (m_828.m_external >= 0 && m_828.m_external + i < entries.count()) {
                trace.info(msgChanged, i);
                traceFlags(flags, m_580[i], externalDriveText);
                setSlotFlags(entries[m_828.m_external + i], flags);
                m_580[i] = flags;
                changed = 1;
            } else {
                trace.info(msgChangedEarly, i);
                traceFlags(flags, m_580[i], externalDriveText);
                m_580[i] = flags;
            }
        }
    }
    if (changed == 1)
        notify(0xc0000000);
}
