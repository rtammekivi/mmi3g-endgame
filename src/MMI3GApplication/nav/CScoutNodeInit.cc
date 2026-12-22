/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc */
#include "scoutError.h"

void *fillMemory(void *data, int value, unsigned int size) __asm__("memset");

extern const char s_nodeError[] __asm__("s_09427210");
extern const char s_linkFile[] __asm__("s_094271a4");

void assertFailed(int level, const char *file, int line) __asm__("FUN_08e8ba78");

int getTableHeader(int table, int *header) __asm__("FUN_08ed08fc");
int getTableHeader(int table, int level, int *header) __asm__("FUN_08ed0964");
int getTableEntry(int table, short index, int *flags, short *node) __asm__("FUN_08ed08ec");
int hasNode(const int *header, short node) __asm__("FUN_08ed0a64");

class CScoutWayStream {
public:
    void init() __asm__("FUN_08ecc730");
    int setWay(int way) __asm__("FUN_08ecdad8");
    int setMode(int mode) __asm__("FUN_08ecdaa4");
    int apply(int link) __asm__("FUN_08248550");
    void close() __asm__("FUN_08ecda50");

private:
    int m_values[20];
};

class CScoutWayName {
public:
    void init() __asm__("FUN_08ed09f4");

    int m_value;
};

struct CScoutEntry {
    short m_node;
    int m_flags;
    int m_state;
};

struct CScoutSettings {
    int m_values[3];
    int m_usesLinks;
    int m_values2[35];
    int m_level;
    int m_table;
};

extern CScoutSettings *scoutSettings __asm__("d_09c452c4");

class CScoutWay {
public:
    void init() __asm__("FUN_0823d474");
    bool close() __asm__("FUN_0823ca58");
    int readFirst() __asm__("FUN_0823c964");
    int readNext() __asm__("FUN_0823d2dc");
    void advance() __asm__("FUN_0823d11c");

private:
    unsigned int m_state;
    CScoutWayStream m_stream;
    short m_node;
    CScoutWayName m_name;
    unsigned int m_flags;
    int m_link;
    CScoutEntry m_entries[8];
    short m_count;
    short m_start;
    short m_end;
};

void CScoutWay::init()
{
    m_node = -1;
    m_stream.init();
    m_name.init();
    fillMemory(&m_flags, 0, sizeof(m_flags));
    m_link = 0;
    m_flags |= 65;
    if (!readFirst())
        SCOUT_ERROR(s_nodeError, 60, 97);
    if (!readNext())
        SCOUT_ERROR(s_nodeError, 60, 103);
    m_start = -1;
    m_end = -1;
    advance();
    m_state = 1;
}

bool CScoutWay::close()
{
    if (m_state != 3 && m_state != 4)
        assertFailed(0, s_linkFile, 248);
    bool hasFailed = false;
    if (m_state == 3) {
        if (m_stream.setWay(m_flags) < 0)
            SCOUT_ERROR(s_nodeError, 74, 257);
        if (!scoutSettings->m_usesLinks) {
            if (m_stream.setMode(m_name.m_value) < 0)
                SCOUT_ERROR(s_nodeError, 74, 266);
        } else if (!m_stream.apply(m_link)) {
            hasFailed = true;
        }
    }
    m_stream.close();
    m_state = 0;
    return !hasFailed;
}

int CScoutWay::readFirst()
{
    m_count = 0;
    if (scoutSettings->m_table != -1) {
        int start;
        int end;
        if (getTableHeader(scoutSettings->m_table, &start) ||
            getTableHeader(scoutSettings->m_table, scoutSettings->m_level, &end))
            return 0;
        for (short i = 0; i <= 7 && m_count <= 7; i++) {
            CScoutEntry *entry = &m_entries[m_count];
            if (getTableEntry(scoutSettings->m_table, i, &entry->m_flags, &entry->m_node) < 0)
                break;
            entry->m_state = 0;
            if (hasNode(&end, entry->m_node) == 1 && !hasNode(&start, entry->m_node) && m_count <= 7)
                m_count++;
        }
    }
    return 1;
}
