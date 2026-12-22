/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevWPSM.h"

extern const char s_state0x[] __asm__("s_09848b7c");
extern const char s_sStoreTrail[] __asm__("s_09848ac8");
extern const char s_format[] __asm__("s_09848ad4");
extern const char s_sStoreMetaInfo[] __asm__("s_09848ad8");
extern const char s_sShowTrail[] __asm__("s_09848ae8");
extern const char s_sDeleteTrail[] __asm__("s_09848af4");
extern const char s_sCleanData[] __asm__("s_09848b04");
extern const char s_sStartRecording[] __asm__("s_09848b10");
extern const char s_sRecording[] __asm__("s_09848b20");
extern const char s_sStopRecording[] __asm__("s_09848b2c");
extern const char s_sMemoryUtilization[] __asm__("s_09848b3c");
extern const char s_sCreateWayPoint[] __asm__("s_09848b50");
extern const char s_sTrackpointOperatingMode[] __asm__("s_09848b60");

CHBString CGNavDevWPSM::stateText() const
{
    CHBString text;
    text.format(s_state0x, name().c_str(), state(), (((unsigned)state() >> STATE_STORING_TRAIL) & 1) ? s_sStoreTrail : s_format, (((unsigned)state() >> STATE_STORING_META_INFO) & 1) ? s_sStoreMetaInfo : s_format, (((unsigned)state() >> STATE_SHOWING_TRAIL) & 1) ? s_sShowTrail : s_format, (((unsigned)state() >> STATE_DELETING_TRAIL) & 1) ? s_sDeleteTrail : s_format, (((unsigned)state() >> STATE_CLEANING_DATA) & 1) ? s_sCleanData : s_format, (((unsigned)state() >> STATE_STARTING_RECORDING) & 1) ? s_sStartRecording : s_format, (((unsigned)state() >> STATE_RECORDING) & 1) ? s_sRecording : s_format, (((unsigned)state() >> STATE_STOPPING_RECORDING) & 1) ? s_sStopRecording : s_format, (((unsigned)state() >> STATE_GETTING_MEMORY_UTILIZATION) & 1) ? s_sMemoryUtilization : s_format, (((unsigned)state() >> STATE_CREATING_WAYPOINT) & 1) ? s_sCreateWayPoint : s_format, (((unsigned)state() >> STATE_SETTING_OPERATING_MODE) & 1) ? s_sTrackpointOperatingMode : s_format);
    return text;
}
