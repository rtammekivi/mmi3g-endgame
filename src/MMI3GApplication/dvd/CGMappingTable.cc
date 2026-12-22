/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CGMappingEntryC1Ev=0x083cd1c8 _ZN7CHBListI14CGMappingEntryE6appendERKS0_=0x083cd4f4 _ZN7CHBListI14CGMappingEntryEC1Ei=0x083cd228 _ZN7CHBListI14CGMappingEntryEixEi=0x083cd290 _Znaj=0x0807e760 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGMappingTable.h"
#include "CHBList.h"

template <> CGMappingEntry &CHBList<CGMappingEntry>::operator[](int i);
template <> void CHBList<CGMappingEntry>::append(const CGMappingEntry &value);
extern CHBList<CGMappingEntry> entries __asm__("d_09cd9ea8");

template <> CHBList<CGMappingEntry>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new CGMappingEntry[m_capacity])), m_default()
{
}

unsigned char CGMappingKey::distance(const CGMappingKey &a, const CGMappingKey &b)
{
    unsigned char distance = 0;
    if (&a == &b)
        goto done;
    if (a.m_mechanicalStatus != b.m_mechanicalStatus) {
        if (a.m_mechanicalStatus & b.m_mechanicalStatus) {
            distance++;
        } else {
            distance = 255;
            goto done;
        }
    }
    if (a.m_discStatus != b.m_discStatus) {
        if (a.m_discStatus & b.m_discStatus) {
            distance++;
        } else {
            distance = 255;
            goto done;
        }
    }
    if (a.m_doorStatus != b.m_doorStatus) {
        if (a.m_doorStatus & b.m_doorStatus) {
            distance++;
        } else {
            distance = 255;
            goto done;
        }
    }
    if (a.m_slotState != b.m_slotState) {
        if (a.m_slotState & b.m_slotState) {
            distance++;
        } else {
            distance = 255;
            goto done;
        }
    }
    if (a.m_driveEnabled != b.m_driveEnabled) {
        if (a.m_driveEnabled & b.m_driveEnabled) {
            distance++;
        } else {
            distance = 255;
            goto done;
        }
    }
    if (a.m_pickupState != b.m_pickupState) {
        if (a.m_pickupState & b.m_pickupState) {
            distance++;
        } else {
            distance = 255;
            goto done;
        }
    }
    if (a.m_command != b.m_command) {
        if (a.m_command & b.m_command) {
            distance++;
        } else {
            distance = 255;
            goto done;
        }
    }
    if (a.m_request != b.m_request) {
        if (a.m_request & b.m_request) {
            distance++;
        } else {
            distance = 255;
            goto done;
        }
    }
done:
    return distance;
}

int CGMappingTable::lookup(const CGMappingKey &key)
{
    int best = -1;
    unsigned minimum = 255;
    for (int i = 0; i < entries.count(); i++) {
        unsigned distance = CGMappingKey::distance(key, entries[i]);
        if (distance < minimum) {
            best = i;
            minimum = distance;
        }
    }
    if (best != -1)
        return entries[best].m_state;
    return 0;
}

void CGMappingTable::fill()
{
    CGMappingEntry entry;
    entry.reset();
    entry.m_state = 4;
    entry.setSlotState(2);
    entry.setMechanicalStatus(3);
    entry.setDiscStatus(1);
    entry.setDoorStatus(1);
    entries.append(entry);
    entry.reset();
    entry.m_state = 7;
    entry.setSlotState(2);
    entry.setMechanicalStatus(5);
    entry.setDiscStatus(1);
    entry.setDoorStatus(1);
    entries.append(entry);
    entry.reset();
    entry.m_state = 5;
    entry.setSlotState(1);
    entry.setMechanicalStatus(5);
    entry.setDiscStatus(2);
    entry.setDoorStatus(1);
    entries.append(entry);
    entry.reset();
    entry.m_state = 6;
    entry.setSlotState(1);
    entry.setMechanicalStatus(3);
    entry.setDiscStatus(2);
    entry.setDoorStatus(1);
    entries.append(entry);
    entry.reset();
    entry.m_state = 6;
    entry.setSlotState(1);
    entry.setMechanicalStatus(3);
    entry.setDiscStatus(6);
    entry.setDoorStatus(1);
    entries.append(entry);
    entry.reset();
    entry.m_state = 6;
    entry.setSlotState(1);
    entry.setMechanicalStatus(3);
    entry.setDiscStatus(0);
    entry.setDoorStatus(1);
    entries.append(entry);
    entry.reset();
    entry.m_state = 6;
    entry.setSlotState(1);
    entry.setMechanicalStatus(3);
    entry.setDiscStatus(3);
    entry.setDoorStatus(1);
    entries.append(entry);
    entry.reset();
    entry.m_state = 3;
    entry.setSlotState(1);
    entry.setMechanicalStatus(5);
    entry.setDiscStatus(4);
    entry.setDoorStatus(2);
    entries.append(entry);
    entry.reset();
    entry.m_state = 2;
    entry.setSlotState(1);
    entry.setMechanicalStatus(5);
    entry.setDiscStatus(3);
    entry.setDoorStatus(2);
    entries.append(entry);
    entry.reset();
    entry.m_state = 1;
    entry.setSlotState(2);
    entry.setMechanicalStatus(5);
    entry.setDiscStatus(1);
    entry.setDoorStatus(2);
    entries.append(entry);
    entry.reset();
    entry.m_state = 8;
    entry.setMechanicalStatus(4);
    entries.append(entry);
    entry.reset();
    entry.m_state = 9;
    entry.setMechanicalStatus(2);
    entries.append(entry);
    entry.reset();
    entry.m_state = 10;
    entry.setSlotState(1);
    entry.setMechanicalStatus(5);
    entry.setDiscStatus(3);
    entry.setDoorStatus(2);
    entry.setDriveEnabled(0);
    entries.append(entry);
    entry.reset();
    entry.m_state = 11;
    entry.setMechanicalStatus(5);
    entry.setDiscStatus(6);
    entries.append(entry);
    entry.reset();
    entry.m_state = 11;
    entry.setMechanicalStatus(2);
    entry.setDiscStatus(6);
    entries.append(entry);
    entry.reset();
    entry.m_state = 11;
    entry.setMechanicalStatus(0);
    entry.setDiscStatus(6);
    entries.append(entry);
}
