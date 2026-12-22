/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

struct SDriveTime {
    int m_distance;
    int m_4[4];
};

struct SGuidanceOptions;

extern char isStartAnnounced __asm__("d_09cb88bd");
extern bool isStartPending __asm__("d_09cb7bd0");
extern bool isStartSpoken __asm__("d_09cb7bd1");

extern const char s_start1[] __asm__("s_09461ee4");
extern const char s_timeError[] __asm__("s_09461ef4");
extern const char s_start2[] __asm__("s_09461f14");
extern const char s_driven[] __asm__("s_09461f2c");
extern const char s_offmap[] __asm__("s_09461f5c");

int kdv_get_timestamp(int kind, SDriveTime *time) __asm__("FUN_08ed61fc");
SGuidanceOptions *navigationOptions() __asm__("FUN_0829ad48");
int isPositionDriven(SGuidanceOptions *options) __asm__("FUN_082870e8");
int sayNetworkLeaving() __asm__("FUN_082a6938");
void announceStart() __asm__("FUN_082adb24");
int drivenDistance() __asm__("FUN_0829d4bc");
int optimizerState() __asm__("FUN_0829d5f4");
void zfsage_esgehtlos() __asm__("FUN_082a6d5c");
int isOffmap() __asm__("FUN_082b453c");
int zfsage_strassennetzverlassen(unsigned int flags) __asm__("FUN_082a6654");
void zfdoit_mache_ggf_startansage(int isQuiet) __asm__("FUN_082adb80");

void zfdoit_mache_ggf_startansage(int isQuiet)
{
    SDriveTime start;
    if (isStartAnnounced)
        return;
    isStartAnnounced = true;
    isStartPending = false;
    rgTrace(&traceInfo, s_start1);
    if (kdv_get_timestamp(0, &start) < 0)
        rgTrace(&traceSpeech, s_timeError);
    if (!isQuiet && isPositionDriven(navigationOptions())) {
        rgTrace(&traceInfo, s_start2);
        if (sayNetworkLeaving())
            announceStart();
    } else {
        int driven = drivenDistance() - start.m_distance;
        rgTrace(&traceDebug, s_driven, driven);
        if (driven <= 30) {
            if (optimizerState() > 5) {
                if (!isQuiet) {
                    announceStart();
                    isStartSpoken = true;
                    zfsage_esgehtlos();
                    isStartPending = false;
                }
            } else if (isOffmap()) {
                if (!isQuiet) {
                    rgTrace(&traceInfo, s_offmap);
                    zfsage_strassennetzverlassen(1);
                }
            }
        }
    }
}
