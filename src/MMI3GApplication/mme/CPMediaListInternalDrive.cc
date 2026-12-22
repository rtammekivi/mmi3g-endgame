/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo internalDriveInfo __asm__("d_09cf787c");
extern const char msgState[] __asm__("s_095e61f4");
extern const char msgPickup[] __asm__("s_095e6214");
extern const char internalDriveText[] __asm__("s_095e60c0");

const char *loaderStateName(int state) __asm__("FUN_08f704cc");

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
    int m_4[93];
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

struct CPickupInfo {
    int m_0;
    int m_4;
    int m_discType;
};

struct CLoaderState {
    int m_0;
    unsigned m_state;
    int m_slot;
};

class CInternalDrive {
public:
    const CPickupInfo &pickupInfo() const { return m_pickup; }
    const CLoaderState &loaderState() const { return m_loader; }
    int loaderStateStatus() const { return m_216; }
    int pickupInfoStatus() const { return m_224; }

private:
    int m_0[36];
    CPickupInfo m_pickup;
    int m_156[7];
    CLoaderState m_loader;
    int m_196[5];
    int m_216;
    int m_220;
    int m_224;
};

struct CDriveEvent {
    int m_0[7];
    unsigned m_property;
};

class CPMediaList {
public:
    void onInternalDriveEvent(const CDriveEvent &event) __asm__("FUN_0876e960");

private:
    void setSlotFlags(CPMedia &media, unsigned flags) __asm__("FUN_0876d644");
    void traceFlags(unsigned current, unsigned previous, const char *drive) __asm__("FUN_0876d9ac");
    void notify(unsigned property) __asm__("FUN_0918cf44");

    int m_0[27];
    CPMediaEntries m_108;
    CInternalDrive *m_484;
    int m_488[21];
    CDriveStatus m_572;
    int m_580[62];
    CDriveSlots m_828;
};

void CPMediaList::onInternalDriveEvent(const CDriveEvent &event)
{
    CHBTrace trace(&internalDriveInfo);
    unsigned flags = m_572.m_flags;
    switch (event.m_property) {
    case 0xc0000000:
        if (m_484->loaderStateStatus() == 2) {
            const CLoaderState &loader = m_484->loaderState();
            trace.info(msgState, loaderStateName(loader.m_state));
            switch (loader.m_state) {
            case 2:
            case 4:
                flags |= 2;
                break;
            case 3:
            case 6:
            case 8:
                flags &= ~46;
                break;
            }
        }
        break;
    case 0xc0000002: {
        trace.info(msgPickup);
        const CPickupInfo &pickup = m_484->pickupInfo();
        if (m_484->pickupInfoStatus() == 2 && pickup.m_discType == 3)
            flags |= 4;
        break;
    }
    }
    if (flags != m_572.m_flags) {
        CPMediaEntries &entries = m_108;
        if (m_828.m_internal >= 0 && m_828.m_internal < entries.count()) {
            traceFlags(flags, m_572.m_flags, internalDriveText);
            m_572.m_flags = flags;
            setSlotFlags(entries[m_828.m_internal], m_572.m_flags);
            notify(0xc0000000);
        }
    }
}
