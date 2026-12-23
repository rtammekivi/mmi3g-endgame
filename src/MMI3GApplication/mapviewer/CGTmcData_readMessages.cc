/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CGTmcEventC1Ev=0x093499d4 _ZN18CGTmcEventCodeListC1Ev=0x0806244c _ZN18CGTmcEventCodeListD1Ev=0x080624a4 _ZN22CGTmcEventLocationListD1Ev=0x093499ac _ZN19CGTmcEventPointListC1Ev=0x08d12aa8 _ZN19CGTmcEventPointListD1Ev=0x08d12e04 */
#include "CGTmcData.h"
#include "CHBString.h"

struct CHBFile;

CHBFile *openFile(const char *name, const char *mode) __asm__("FUN_0804b778");
int scanFile(CHBFile *file, const char *format, ...) __asm__("FUN_0804976c");
int printFile(CHBFile *file, const char *format, ...) __asm__("FUN_0804a7f0");
int closeFile(CHBFile *file) __asm__("FUN_0804b98c");

extern CHBFile standardOutput __asm__("d_09a61098");
extern CHBFile standardError __asm__("d_09a61720");
extern const char s_read[] __asm__("s_09a13ca4");
extern const char s_messages[] __asm__("s_09a13a04");
extern const char s_id[] __asm__("s_09a13ca8");
extern const char s_idError[] __asm__("s_09a13cb0");
extern const char s_flags[] __asm__("s_09a13cd0");
extern const char s_noFlags[] __asm__("s_09a13ce0");
extern const char s_events[] __asm__("s_09a13d04");
extern const char s_event[] __asm__("s_09a13a28");
extern const char s_eventError[] __asm__("s_09a13d10");
extern const char s_eventsError[] __asm__("s_09a13d2c");
extern const char s_listEnd[] __asm__("s_09a13a2c");
extern const char s_codes[] __asm__("s_09a13a30");
extern const char s_code[] __asm__("s_09a13a3c");
extern const char s_codeError[] __asm__("s_09a13d48");
extern const char s_codesError[] __asm__("s_09a13d64");
extern const char s_positions[] __asm__("s_09a13a50");
extern const char s_position[] __asm__("s_09a13a60");
extern const char s_positionError[] __asm__("s_09a13d80");
extern const char s_positionsError[] __asm__("s_09a13d9c");
extern const char s_message[] __asm__("s_09a13db8");

void CGTmcData::readMessages(const CHBString &name)
{
    CHBFile *file = openFile(name.c_str(), s_read);
    if (!file)
        return;
    for (int i = m_events.count() - 1; i >= 0; i--)
        deleteMessage(m_events.at(i).m_id);
    int count = 0;
    if (scanFile(file, s_messages, &count) == 1) {
        for (int i = 0; i < count; i++) {
            CGTmcEvent event;
            if (scanFile(file, s_id, &event.m_id) != 1)
                printFile(&standardError, s_idError);
            int isOnRoute = 0;
            int isBothDirections = 0;
            if (scanFile(file, s_flags, &isOnRoute, &isBothDirections) == 2) {
                event.m_isOnRoute = isOnRoute != 0;
                event.m_isBothDirections = isBothDirections != 0;
            } else {
                printFile(&standardError, s_noFlags, event.m_id);
            }
            int codeCount;
            if (scanFile(file, s_events, &codeCount) == 1) {
                event.m_codes.reserve(codeCount);
                for (int j = 0; j < codeCount; j++) {
                    int code = 0;
                    if (scanFile(file, s_event, &code) == 1)
                        event.m_codes.append(code);
                    else
                        printFile(&standardError, s_eventError);
                }
            } else {
                printFile(&standardError, s_eventsError);
            }
            scanFile(file, s_listEnd);
            int locationCount = 0;
            if (scanFile(file, s_codes, &locationCount) == 1) {
                event.m_locations.reserve(locationCount);
                for (int j = 0; j < locationCount; j++) {
                    int location = 0;
                    int subType = 0;
                    int table = 0;
                    int country = 0;
                    if (scanFile(file, s_code, &location, &subType, &table, &country) == 4)
                        event.m_locations.append(CGTmcEventLocation(location, subType, table, country));
                    else
                        printFile(&standardError, s_codeError);
                }
            } else {
                printFile(&standardError, s_codesError);
            }
            scanFile(file, s_listEnd);
            int pointCount = 0;
            if (scanFile(file, s_positions, &pointCount) == 1) {
                event.m_points.reserve(pointCount);
                for (int j = 0; j < pointCount; j++) {
                    int x = 0;
                    int y = 0;
                    if (scanFile(file, s_position, &x, &y) == 2)
                        event.m_points.append(CGTmcEventPoint(x, y));
                    else
                        printFile(&standardError, s_positionError);
                }
            } else {
                printFile(&standardError, s_positionsError);
            }
            scanFile(file, s_listEnd);
            printFile(&standardOutput, s_message, event.m_id);
            addMessage(event);
        }
    }
    closeFile(file);
    m_version++;
    update();
}
