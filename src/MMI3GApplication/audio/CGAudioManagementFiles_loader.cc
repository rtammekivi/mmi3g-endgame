/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CLoaderSlotsC1Ev=0x08f6fa48 _ZN12CLoaderSlotsD1Ev=0x08f6fa14 _ZN15CSlotStatusListC1Ev=0x0844b610 _ZN15CSlotStatusListD1Ev=0x0844b764 _ZN13CSlotNameListC1Ev=0x0844b980 _ZN13CSlotNameListD1Ev=0x0844b78c _ZN9CSlotNameC1Ev=0x08f70374 _ZN9CSlotNameD1Ev=0x08077774 */
#include "CGAudioManagementFiles.h"

extern const CHBTraceInfo traceLoaderInfo __asm__("d_09ce1c78");
extern const char sHandle[] __asm__("s_0958e2e4");
extern const char sUnknownState[] __asm__("s_0958e300");
extern const char sSlotEmpty[] __asm__("s_0958e338");
extern const char sDiskIn[] __asm__("s_0958e368");
extern const char sNoContent[] __asm__("s_0958e394");
extern const char sUnreadable[] __asm__("s_0958e3b0");
extern const char sSlotUnknown[] __asm__("s_0958e3e0");
extern const char sLoaderInfo[] __asm__("s_0958e40c");

const char *mechanicalStatusName(const int &status) __asm__("FUN_08f70164");
const char *driveDoorStatusName(const int &status) __asm__("FUN_08f70244");

enum { LOADER_EMPTY, LOADER_LOADED, LOADER_LOADING, LOADER_EJECTING };
enum { DISC_NONE = 0, DISC_CHECKING = 1, DISC_LOADING = 2, DISC_EJECTING = 3, DISC_READABLE = 4, DISC_UNREADABLE = 5, DISC_FAILED = 6 };
enum { MECHANICAL_IDLE = 0, MECHANICAL_LOADING = 2, MECHANICAL_EJECTING = 4, MECHANICAL_LOADED = 5 };
enum { DOOR_CLOSED = 1, DOOR_OPEN = 2 };
enum { SLOT_UNKNOWN = 0, SLOT_DISK_IN = 1, SLOT_EMPTY = 2, SLOT_UNREADABLE = 4, SLOT_NO_CONTENT = 5 };
enum { MEDIUM_TYPE_DATA = 3, MEDIUM_CHECKING = 6 };

void CGAudioManagementDevCtrl::sendLoaderInfo()
{
    CHBTrace trace(&traceLoaderInfo);
    trace.info(sHandle);
    int discStatus = DISC_NONE;
    switch (m_loaderState) {
    case LOADER_EMPTY:
        discStatus = DISC_NONE;
        break;
    case LOADER_LOADED: {
        int state = m_activeMedium != 0 && m_media.count() != 0 ? m_media[m_activeMedium - 1].m_state : MEDIUM_CHECKING;
        switch (state) {
        case 6:
            discStatus = DISC_CHECKING;
            break;
        case 7:
            discStatus = DISC_UNREADABLE;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            discStatus = DISC_READABLE;
            break;
        default:
            if (m_error == 1)
                discStatus = DISC_FAILED;
            else
                discStatus = DISC_NONE;
            break;
        }
        break;
    }
    case LOADER_LOADING:
        discStatus = DISC_LOADING;
        break;
    case LOADER_EJECTING:
        discStatus = DISC_EJECTING;
        break;
    default:
        trace.warning(sUnknownState);
        discStatus = DISC_NONE;
        break;
    }
    int mechanicalStatus = MECHANICAL_IDLE;
    switch (m_loaderState) {
    case LOADER_EMPTY:
        mechanicalStatus = MECHANICAL_IDLE;
        break;
    case LOADER_LOADED:
        mechanicalStatus = MECHANICAL_LOADED;
        break;
    case LOADER_LOADING:
        mechanicalStatus = MECHANICAL_LOADING;
        break;
    case LOADER_EJECTING:
        mechanicalStatus = MECHANICAL_EJECTING;
        break;
    default:
        trace.warning(sUnknownState);
        mechanicalStatus = MECHANICAL_IDLE;
        break;
    }
    CLoaderSlots slots;
    slots.m_activeSlot = m_activeMedium - (m_activeMedium != 0);
    CSlotStatusList statuses;
    CSlotNameList names;
    for (int i = 0; i < m_media.count(); i++) {
        CSlotName name;
        name = m_media[i].m_name;
        names.append(name);
        switch (m_media[i].m_state) {
        case 6:
            statuses.append(SLOT_EMPTY);
            trace.info(sSlotEmpty, i);
            break;
        case 1:
        case 2:
        case 3:
        case 5:
            statuses.append(SLOT_DISK_IN);
            trace.info(sDiskIn, i);
            break;
        case 4:
            if (m_media[i].m_type == MEDIUM_TYPE_DATA) {
                trace.info(sNoContent, i);
                statuses.append(SLOT_NO_CONTENT);
            } else {
                statuses.append(SLOT_DISK_IN);
            }
            break;
        case 7:
            statuses.append(SLOT_UNREADABLE);
            trace.info(sUnreadable, i);
            break;
        case 0:
            statuses.append(SLOT_UNKNOWN);
            trace.info(sSlotUnknown, i);
            break;
        default:
            statuses.add(SLOT_UNKNOWN);
            break;
        }
    }
    slots.setStatuses(statuses);
    slots.setNames(names);
    int doorStatus = DOOR_CLOSED;
    if (mechanicalStatus == MECHANICAL_LOADED && slots.m_statuses.count() > 0 && slots.m_statuses[slots.m_activeSlot] == SLOT_DISK_IN
        && discStatus != DISC_LOADING)
        doorStatus = DOOR_OPEN;
    if (trace.isEnabled(64)) {
        trace.debug(sLoaderInfo, mechanicalStatusName(mechanicalStatus), slots.activeSlot(), driveDoorStatusName(doorStatus));
    }
    m_loaderListener->loaderInfo(mechanicalStatus, discStatus, doorStatus, slots);
    if (m_oldMediaState == 5 && m_mediaState == 3)
        updateMedium();
}
