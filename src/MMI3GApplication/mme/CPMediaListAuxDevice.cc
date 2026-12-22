/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo auxInfo __asm__("d_09cf790c");
extern const char msgCableCode[] __asm__("s_095e626c");
extern const char msgAuxAv[] __asm__("s_095e6294");
extern const char msgAux[] __asm__("s_095e62bc");
extern const char msgNotification[] __asm__("s_095e62e0");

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
    int m_4[82];
};

class CPMediaList {
public:
    void updateAuxDevice(int notification) __asm__("FUN_0876ebb4");

private:
    const char *cableCodeName(int code) __asm__("FUN_0876d568");
    void notify(unsigned property) __asm__("FUN_0918cf44");

    int m_0[44];
    CPSlots m_176;
    int m_508;
};

void CPMediaList::updateAuxDevice(int notification)
{
    CHBTrace trace(&auxInfo);
    CPSlots &slots = m_176;
    int changed = 0;
    for (int i = 0; i < slots.count(); i++) {
        CPSlot &slot = slots[i];
        if (slot.m_id == 0) {
            int aux = slot.m_type == 8 || slot.m_type == 11;
            if (!aux)
                continue;
            if (trace.isEnabled(64))
                trace.debug(msgCableCode, i, cableCodeName(m_508));
            if (m_508 == 10) {
                if (trace.isEnabled(64))
                    trace.debug(msgAuxAv);
                if (slot.m_type != 11) {
                    slot.m_type = 11;
                    changed = 1;
                }
            } else {
                if (trace.isEnabled(64))
                    trace.debug(msgAux);
                if (slot.m_type != 8) {
                    slot.m_type = 8;
                    changed = 1;
                }
            }
            trace.info(msgNotification, notification, changed);
            if (notification == 1 && changed)
                notify(0xc0000002);
            break;
        }
    }
}
