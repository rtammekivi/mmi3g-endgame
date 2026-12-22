/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGDriveImpl.h"

extern const char s_slotPosition[] __asm__("s_094f5dfc");
extern const char s_select[] __asm__("s_094f5e68");
extern const char s_abort[] __asm__("s_094f5e8c");
extern const char s_speed[] __asm__("s_094f5e9c");
extern const char s_slotInformation[] __asm__("s_094f61f4");
extern const char s_slotCount[] __asm__("s_094f6220");
extern const char s_slotState[] __asm__("s_094f6234");

extern const CHBTraceInfo traceRequest __asm__("d_09cd9e78");
extern const CHBTraceInfo traceUpdate __asm__("d_09cd9e6c");

extern const int currentSlot __asm__("d_094f5dd4");

const char *discTypeName(int type) __asm__("FUN_08f70480");
const char *driveSpeedName(int speed) __asm__("FUN_08f707a8");
const char *slotStateName(int state) __asm__("FUN_08f706d4");

void CGDriveIf::requestSelect(const int &slot)
{
    CHBTrace trace(&traceRequest);
    if (trace.isEnabled(8)) {
        trace.info(s_select);
        trace.info(s_slotPosition, slot);
    }
    m_drive->dispatchDriveCmd(CGDriveImpl::Select, 1, slot, 1, 1);
}

void CGDriveIf::requestAbort()
{
    CHBTrace trace(&traceRequest);
    trace.info(s_abort);
    m_drive->dispatchDriveCmd(CGDriveImpl::Abort, 1, currentSlot, 1, 1);
}

void CGDriveIf::setDriveSpeed(const int &discType, const int &speed, const int &value)
{
    CHBTrace trace(&traceRequest);
    trace.info(s_speed, discTypeName(discType), driveSpeedName(speed), value);
    m_drive->setDriveSpeed(discType, speed, value);
}

void CGDriveIf::updateSlotInformation(const CDriveSlotList &slots)
{
    CHBTrace trace(&traceUpdate);
    if (trace.isEnabled(8)) {
        trace.info(s_slotInformation);
        trace.info(s_slotCount, slots.count());
        for (int i = 0; i < slots.count(); i++)
            trace.info(s_slotState, i, slotStateName(slots[i]));
    }
    setSlotInformation(slots);
}
