/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/gps -Isrc/MMI3GApplication/hb -fcheck-new */
#include "CGpsReceiver.h"

void CGpsReceiver::readUbxMonitor(const unsigned char *frame)
{
    switch (frame[3]) {
    case 4:
        readUbxVersion(frame);
        break;
    case 9:
        readUbxHardware(frame);
        break;
    }
}

void CGpsReceiver::readUbxNavigation(const unsigned char *frame)
{
    switch (frame[3]) {
    case 2:
        readUbxPosition(frame);
        break;
    case 4:
        readUbxDilution(frame);
        break;
    case 6:
        readUbxFix(frame);
        break;
    case 18:
        readUbxVelocity(frame);
        break;
    case 33:
        readUbxTime(frame);
        break;
    case 48:
        readUbxSatellites(frame);
        break;
    }
}
