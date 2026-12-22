/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CMOSTChannelConfigC1ERKS_=0x081c4e1c _ZN18CMOSTChannelConfigD1Ev=0x081c412c _ZN14CMOSTSubDeviceC2EiPKci18CMOSTChannelConfig=0x081cbcec _ZN15CMOSTWaveDeviceC1EiPKci18CMOSTChannelConfig=0x0854b53c _ZTV15CMOSTWaveDevice=0x095570c4 */
#include "CGWavePlayerConfig.h"

CMOSTWaveDevice::CMOSTWaveDevice(int instanceId, const char *subsystem, int mode, CMOSTChannelConfig channels)
    : CMOSTSubDevice(instanceId, subsystem, mode, channels)
{
}
