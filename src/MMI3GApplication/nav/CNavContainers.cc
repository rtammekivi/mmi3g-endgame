/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CNavStringC1EPKc=0x080b63fc _ZN11CNdlManagerC1Ev=0x0823484c _ZN12CNdlFileListC1Ev=0x08234634 _ZN13CRouteSectionC1Ev=0x0822da18 _ZN14CRouteSectionsC1Ev=0x0822c504 _ZN15CNdlManagerBaseC2Ev=0x08234292 _ZN6CWayIdC1Eii=0x082083a0 _ZN6CWayIdC1Ev=0x0820827c _ZN9CNdlTableC1Ev=0x082342ec _ZN9CWayTableC1Ev=0x08209a08 _ZTV11CNdlManager=0x0942595c _ZTV14CRouteSections=0x09423e78 __movstrSI12_i4=0x0804d180 */
#pragma interface

extern "C" void *memset(void *data, int value, unsigned int size);
extern "C" void *memcpy(void *to, const void *from, unsigned int size);

class CNavString {
public:
    CNavString(const char *text);

private:
    int m_values[8];
};

class CNdlTable {
public:
    CNdlTable();

private:
    int m_values[13];
};

class CNdlFileList {
public:
    CNdlFileList();

private:
    int m_values[2];
};

class CNdlManagerBase {
public:
    CNdlManagerBase();
    virtual ~CNdlManagerBase();
};

extern const char s_ndlName[] __asm__("s_09425a38");

class CNdlManager : public CNdlManagerBase {
public:
    CNdlManager();
    virtual ~CNdlManager();

private:
    int m_database;
    CNdlTable m_tables[20];
    CNavString m_name;
    volatile int m_isReady;
    volatile int m_userCount;
    CNdlFileList m_files;
    volatile int m_handleCount;
    volatile int m_isStopping;
    int m_state;
};

CNdlManager::CNdlManager()
    : m_database(0), m_name(s_ndlName), m_isReady(1), m_userCount(0), m_handleCount(0), m_isStopping(0), m_state(0)
{
}

class CWayId {
public:
    CWayId();
    CWayId(int way, int segment);

    int m_wayId;
    int m_segment;
    int m_offset;
};

class CWayTable {
public:
    CWayTable();
    int contains(const CWayId &way) __asm__("FUN_08209b60");

private:
    int m_values[6];
};

struct CSectionTime {
    int m_time;
    short m_type;
};

class CRouteSection {
public:
    CRouteSection();
    void init(const CWayId &way, const CSectionTime *time, int length, int level, int count) __asm__("FUN_0822da74");

private:
    CWayId m_way;
    char m_name[128];
    char m_text[384];
    int m_length;
    int m_time;
    short m_type;
    int m_count;
    int m_first;
    int m_last;
};

void CRouteSection::init(const CWayId &way, const CSectionTime *time, int length, int level, int count)
{
    m_way = way;
    m_name[0] = 0;
    m_text[0] = 0;
    m_length = length;
    m_time = time->m_time;
    m_type = time->m_type;
    m_count = count;
    m_first = 0;
    m_last = 0;
}

class CRouteSections {
public:
    CRouteSections();
    virtual ~CRouteSections();

    int find(const CWayId &way) __asm__("FUN_0822c6b4");
    bool add(const CSectionTime *time, int way, int segment, short length, short level, int maximum) __asm__("FUN_0822c6e8");

private:
    int m_length;
    int m_time;
    int m_delay;
    int m_first;
    int m_current;
    int m_state;
    short m_type;
    CWayId m_id;
    int m_maximum;
    unsigned int m_count;
    int m_last;
    CWayTable m_table;
    CWayId m_ids[120];
    unsigned int m_sectionCount;
    CRouteSection m_sections[20];
    int m_totalLength;
    int m_totalTime;
    int m_totalDelay;
    int m_tollLength;
    int m_ferryLength;
    int m_ferryTime;
    int m_motorwayLength;
    int m_motorwayTime;
    int m_sum;
};

CRouteSections::CRouteSections()
    : m_length(0), m_time(0), m_delay(0), m_first(0), m_current(0), m_state(0), m_type(0), m_maximum(120), m_count(0),
      m_last(-1), m_sectionCount(0), m_totalLength(0), m_totalTime(0), m_totalDelay(0), m_tollLength(0), m_ferryLength(0), m_ferryTime(0), m_motorwayLength(0), m_motorwayTime(0), m_sum(0)
{
}

int CRouteSections::find(const CWayId &way)
{
    for (unsigned int i = 0; i < m_count; i++) {
        if (m_ids[i].m_wayId == way.m_wayId && m_ids[i].m_segment == way.m_segment)
            return i;
    }
    return -1;
}

bool CRouteSections::add(const CSectionTime *time, int way, int segment, short length, short level, int maximum)
{
    m_ferryTime++;
    CWayId id(way, segment);
    if (m_table.contains(id)) {
        int index = find(id);
        if (index >= 0) {
            m_ferryLength++;
            m_totalDelay++;
            if (m_sectionCount <= 19) {
                m_sections[m_sectionCount].init(id, time, length, level, index);
                m_sectionCount++;
            }
        }
    }
    return m_totalLength > maximum;
}
