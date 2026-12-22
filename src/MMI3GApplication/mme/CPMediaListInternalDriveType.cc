/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo updateTypeInfo __asm__("d_09cf78c4");
extern const char msgRevision[] __asm__("s_095e5c6c");
extern const char msgFilesystem[] __asm__("s_095e5ce0");
extern const char msgNoPickupInfo[] __asm__("s_095e5d1c");
extern const char msgNoLoaderState[] __asm__("s_095e5d44");

const char *loaderStateName(int state) __asm__("FUN_08f704cc");

struct CPMedia {
    const long long &fid() const { return m_fid; }
    int type() const { return m_type; }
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

struct CPickupInfo {
    int m_0;
    int m_4;
    int m_discType;
};

struct CLoaderState {
    int slot() const { return m_slot; }
    int state() const { return m_state; }
    int m_0;
    int m_state;
    int m_slot;
};

struct CPropertyStates {
    int m_0[7];
    int m_loaderState;
    int m_32;
    int m_pickupInfo;
};

class CInternalDrive {
public:
    const CPickupInfo &pickupInfo() const { return m_pickup; }
    const CLoaderState &loaderState() const { return m_loader; }
    const CPickupInfo &pickupInfo(int &status) const { status = m_224; return m_pickup; }
    const CLoaderState &loaderState(int &status) const { status = m_216; return m_loader; }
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

struct CDriveSet {
    int m_0[10];
    CInternalDrive *m_internal;
};

class CPMediaList {
public:
    void updateInternalDriveType(CPMedia &media, int slot) __asm__("FUN_0876d768");

private:
    int m_0[111];
    CDriveSet m_444;
};

void CPMediaList::updateInternalDriveType(CPMedia &media, int slot)
{
    if (media.m_mediatype == 3) {
        CHBTrace trace(&updateTypeInfo);
        int status;
        const CLoaderState &loader = m_444.m_internal->loaderState(status);
        if (trace.isEnabled(64)) {
            int driveSlot = loader.m_slot;
            const char *name = loaderStateName(loader.m_state);
            trace.debug(msgRevision, media.m_fid, media.m_type, driveSlot, slot, name);
        }
        if (status == 2) {
            int pickupStatus;
            const CPickupInfo &pickup = m_444.m_internal->pickupInfo(pickupStatus);
            if (pickupStatus == 2) {
                if (media.m_type == 7) {
                    trace.info(msgFilesystem, slot, pickup.m_discType);
                    switch (pickup.m_discType) {
                    case 1:
                        media.m_type = 6;
                        break;
                    case 2:
                        media.m_type = 5;
                        break;
                    }
                }
            } else {
                trace.warning(msgNoPickupInfo);
            }
        } else {
            trace.warning(msgNoLoaderState);
        }
    }
}
