/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "CWayPosition.h"

extern const char s_floatFormat[] __asm__("s_09422a68");

struct CSpeedDetails {
    CWayPoint m_start;
    int m_values[14];
};

int readSegmentDetails(int way, int segment, CSpeedDetails *details) __asm__("FUN_08220da0");
int readSpeedText(const int *way, int count, int size, char *text, CWayPoint point, int type) __asm__("FUN_08edb030");
int scanText(const char *text, const char *format, ...) __asm__("FUN_08e856e8");
bool readSpeed(int way, int segment, char *text, int *speed) __asm__("FUN_08221424");

bool readSpeed(int way, int segment, char *text, int *speed)
{
    bool isRead = false;
    CSpeedDetails details;
    if (readSegmentDetails(way, segment, &details)) {
        int id = segment & 0xffff7ffe;
        float value;
        if (!readSpeedText(&id, 1, 1000, text, details.m_start, 224)) {
            if (scanText(text, s_floatFormat, &value) == 1) {
                *speed = (int)(value * 60.0);
                isRead = true;
            }
        }
    }
    return isRead;
}
