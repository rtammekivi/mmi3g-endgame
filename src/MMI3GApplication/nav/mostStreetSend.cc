/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

extern "C" void *memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08049910");

struct SStreetTable {
    unsigned int m_flags;
    int m_4;
    int m_first;
    int m_last;
    int m_16;
    char m_name[256];
};

struct SMostConnection {
    char m_0[20];
    int m_isOpen;
};

struct SMostText {
    int m_0;
    int m_property;
    int m_8;
    int m_id;
    char m_text[2048];
};

extern SStreetTable currentStreetTable __asm__("d_09cb81ec");
extern SStreetTable nextStreetTable __asm__("d_09cb8300");
extern char mostVersion[2] __asm__("d_09cb8528");

extern const char s_nextpos[] __asm__("s_09464640");
extern const char s_currpos[] __asm__("s_09464648");
extern const char s_most[] __asm__("s_09464650");

SMostConnection *mostConnection() __asm__("FUN_081fcbac");
int sendMost(SMostConnection *connection, const SMostText *message, int size, int flags) __asm__("FUN_08ea1938");
int sendStreet(int part) __asm__("FUN_082b535c");

int sendStreet(int part)
{
    SMostText message;
    int property;
    const char *name;
    SStreetTable *table;
    if (part == 1) {
        property = 0x108;
        name = s_nextpos;
        table = &nextStreetTable;
    } else if (part == 0) {
        property = 0xdb;
        name = s_currpos;
        table = &currentStreetTable;
    } else {
        return -10;
    }
    if (!(table->m_flags & 3))
        return -11;
    if ((table->m_flags & 1) && mostVersion[part]) {
        table->m_flags |= 4;
        return 0;
    }
    table->m_flags &= ~4;
    SMostConnection *connection = mostConnection();
    if (connection && connection->m_isOpen) {
    message.m_0 = 0;
    message.m_8 = 0;
    message.m_property = property;
    memcpy(&message.m_id, &table->m_16, 260);
    rgTrace(&traceDebug, s_most, name, message.m_text);
    int result = sendMost(connection, &message, sizeof(message), 0) >= 0 ? 1 : -12;
    if (result > 0) {
        table->m_flags |= 4;
        mostVersion[part] = table->m_flags & 1;
    } else {
        mostVersion[part] = 0;
    }
    return result;
    }
    return -13;
}
