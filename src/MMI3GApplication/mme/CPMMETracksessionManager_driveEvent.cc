/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CPMMETracksessionManager.h"

enum { EVENT_DRIVE = 0x80000001 };
enum { DRIVE_EVENT_REMOVED = 0, DRIVE_EVENT_INVALID = 1, DRIVE_EVENT_REPLACED = 10 };
enum { DEVICE_TYPE_USB = 2 };

void CPMMETracksessionManager::onDriveEvent(const SDriveModelEvent &event)
{
    if (event.m_id == EVENT_DRIVE) {
        CPMediaDriveModel *drive = m_drive;
        int state = drive->state();
        const int &driveEvent = drive->event();
        if (state == 2) {
            const unsigned long long &medium = drive->eventMedium();
            if (drive->mediumState() != 2)
                return;
            switch (driveEvent) {
            case DRIVE_EVENT_REMOVED:
            case DRIVE_EVENT_INVALID:
                invalidateMedium(medium);
                break;
            case DRIVE_EVENT_REPLACED:
                if (medium == m_establishedMedium) {
                    const CMediumInfo &replaced = m_manager->getMedium(medium);
                    const CMediumInfo &established = m_manager->getMedium(m_establishedMedium);
                    if (replaced.m_deviceType == DEVICE_TYPE_USB && established.m_deviceType == DEVICE_TYPE_USB)
                        invalidateMedium(medium);
                }
                break;
            }
        }
    }
}
