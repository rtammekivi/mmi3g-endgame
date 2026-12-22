/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
struct CWayRecord {
    int m_header[3];
    int m_shape[4];
    int m_type;
    int m_values[6];
    int m_startLink;
    int m_endLink;
    int m_reserved;
};

int getWayRecord(unsigned int way, unsigned int direction, CWayRecord *record) __asm__("FUN_082731a4");
int getWayLinks(unsigned int way, unsigned int direction, CWayRecord *record) __asm__("FUN_082731bc");
int getWayShape(const int *shape, int first, int second, int third, int fourth) __asm__("FUN_0822384c");

bool getWayType(unsigned int way, char *type) __asm__("FUN_08223d64");
void getLinks(unsigned int way, int *start, int *end) __asm__("FUN_08223d18");
int getShape(unsigned int way, int first, int second, int third, int fourth) __asm__("FUN_08223ad0");

bool getWayType(unsigned int way, char *type)
{
    bool found = false;
    CWayRecord record;
    if (getWayRecord(way & 0xffff7ffe, way & 1, &record) == 0) {
        *type = record.m_type & 7;
        found = true;
    }
    return found;
}

void getLinks(unsigned int way, int *start, int *end)
{
    CWayRecord record;
    if (getWayLinks(way & 0xffff7ffe, way & 1, &record) == 0) {
        *start = record.m_startLink;
        *end = record.m_endLink;
    } else {
        *start = 0;
        *end = 0;
    }
}

int getShape(unsigned int way, int first, int second, int third, int fourth)
{
    CWayRecord record;
    if (getWayRecord(way, 0, &record))
        return 0;
    return getWayShape(record.m_shape, first, second, third, fourth);
}

class CWayRecordPair {
public:
    void load(unsigned int way, CWayRecord **current, CWayRecord **previous) __asm__("FUN_0822e3b8");

private:
    int m_header[8];
    CWayRecord m_records[2];
};

void CWayRecordPair::load(unsigned int way, CWayRecord **current, CWayRecord **previous)
{
    CWayRecord *old = *current;
    *previous = old;
    if (&m_records[0] == old)
        *current = &m_records[1];
    else
        *current = &m_records[0];
    if (getWayRecord(way & 0xffff7ffe, way & 1, *current))
        *current = 0;
}
