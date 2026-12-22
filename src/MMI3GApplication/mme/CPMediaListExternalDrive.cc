/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo externalDriveInfo __asm__("d_09cf7870");
extern const char msgSlotInformation[] __asm__("s_095e65d8");
extern const char msgDriveState[] __asm__("s_095e6608");
extern const char msgDriveStateName[] __asm__("s_095e6630");
extern const char msgUnavailable[] __asm__("s_095e665c");
extern const char msgAvailable[] __asm__("s_095e66b8");
extern const char msgExtraInformation[] __asm__("s_095e6714");
extern const char msgVolumeName[] __asm__("s_095e673c");

const char *driveStateName(int state) __asm__("FUN_08f70568");

struct CPSlot {
    long long m_id;
    unsigned m_type;
    int m_12[2];
    unsigned m_flags;
};

class CPSlots {
public:
    int count() const { return m_count; }
    CPSlot &operator[](int index) __asm__("FUN_0876eb7c");

private:
    int m_count;
    int m_4[77];
};

struct CDriveState {
    int m_0;
    int m_state;
};

class CSlotTexts {
public:
    int count() const { return m_count; }
    const CHBString &operator[](int index) const __asm__("FUN_085f0cc8");

private:
    int m_count;
};

class CExternalDrive {
public:
    const CDriveState &driveState() const { return m_172; }
    const CSlotTexts &slotTexts() const { return m_196; }

private:
    int m_0[43];
    CDriveState m_172;
    int m_180[4];
    CSlotTexts m_196;
};

struct CDriveEvent {
    int m_0[7];
    unsigned m_property;
};

class CPMediaList {
public:
    void onExternalDriveEvent(const CDriveEvent &event) __asm__("FUN_0876f314");

    void setAvailable(int available) { m_640 = available; }

private:
    void updateExternalSlots(const CExternalDrive *drive) __asm__("FUN_0876f174");
    void setVolumeName(const CHBString &name, CHBString &volume) __asm__("FUN_0876e4e0");
    void notify(unsigned property) __asm__("FUN_0918cf44");

    int m_0[44];
    CPSlots m_176;
    CExternalDrive *m_488;
    int m_492[31];
    CHBString m_616[6];
    int m_640;
};

void CPMediaList::onExternalDriveEvent(const CDriveEvent &event)
{
    CHBTrace trace(&externalDriveInfo);
    switch (event.m_property) {
    case 0xc0000004:
        trace.info(msgSlotInformation);
        updateExternalSlots(m_488);
        break;
    case 0xc0000001: {
        trace.info(msgDriveState);
        const CDriveState &state = m_488->driveState();
        if (trace.isEnabled(64))
            trace.debug(msgDriveStateName, driveStateName(state.m_state));
        if (state.m_state == 12)
            setAvailable(0);
        else
            setAvailable(1);
        int changed = 0;
        CPSlots &slots = m_176;
        for (int i = 0; i < slots.count(); i++) {
            CPSlot &slot = slots[i];
            if (slot.m_type == 5) {
                if (!m_640) {
                    if (!((slot.m_flags >> 3) & 1)) {
                        slot.m_flags |= 8;
                        trace.info(msgUnavailable, i, slot.m_id);
                        changed = 1;
                    }
                } else {
                    if ((slot.m_flags >> 3) & 1) {
                        slot.m_flags &= ~8;
                        trace.info(msgAvailable, i, slot.m_id);
                        changed = 1;
                    }
                }
            }
        }
        if (changed)
            notify(0xc0000002);
        break;
    }
    case 0xc0000005: {
        trace.info(msgExtraInformation);
        const CSlotTexts &texts = m_488->slotTexts();
        for (int i = 0; i < texts.count() && i <= 5; i++) {
            if (trace.isEnabled(64))
                trace.debug(msgVolumeName, i, texts[i].c_str());
            setVolumeName(texts[i], m_616[i]);
        }
        break;
    }
    }
}
