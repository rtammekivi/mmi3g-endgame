/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  */
#include "CGTmcData.h"
#include "CHBString.h"

struct CHBFile;

CHBFile *openFile(const char *name, const char *mode) __asm__("FUN_0804b778");
int printFile(CHBFile *file, const char *format, ...) __asm__("FUN_0804a7f0");
int closeFile(CHBFile *file) __asm__("FUN_0804b98c");

extern const char s_write[] __asm__("s_09a13a00");
extern const char s_messages[] __asm__("s_09a13a04");
extern const char s_message[] __asm__("s_09a13a14");
extern const char s_event[] __asm__("s_09a13a28");
extern const char s_listEnd[] __asm__("s_09a13a2c");
extern const char s_codes[] __asm__("s_09a13a30");
extern const char s_code[] __asm__("s_09a13a3c");
extern const char s_positions[] __asm__("s_09a13a50");
extern const char s_position[] __asm__("s_09a13a60");
extern const char s_messageEnd[] __asm__("s_09a13a6c");

void CGTmcData::writeMessages(const CHBString &name) const
{
    CHBFile *file = openFile(name.c_str(), s_write);
    if (!file)
        return;
    printFile(file, s_messages, m_events.count());
    for (int i = 0; i < m_events.count(); i++) {
        const CGTmcEvent *event = m_events.at(i).m_event;
        printFile(file, s_message, event->m_id, event->m_codes.count());
        for (int j = 0; j < event->m_codes.count(); j++)
            printFile(file, s_event, event->m_codes.at(j));
        printFile(file, s_listEnd);
        printFile(file, s_codes, event->m_locations.count());
        for (int j = 0; j < event->m_locations.count(); j++) {
            unsigned short location = event->m_locations.at(j).m_location;
            unsigned char subType = event->m_locations.at(j).m_subType;
            unsigned char table = event->m_locations.at(j).m_table;
            unsigned char country = event->m_locations.at(j).m_country;
            printFile(file, s_code, location, subType, table, country);
        }
        printFile(file, s_listEnd);
        printFile(file, s_positions, event->m_points.count());
        for (int j = 0; j < event->m_points.count(); j++)
            printFile(file, s_position, event->m_points.at(j).x(), event->m_points.at(j).y());
        printFile(file, s_listEnd);
    }
    printFile(file, s_messageEnd);
    closeFile(file);
}
