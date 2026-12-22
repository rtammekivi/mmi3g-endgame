/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CNavStringC1EPKc=0x080b63fc _ZN11CNdlManagerC1Ev=0x0823484c _ZN12CNdlFileListC1Ev=0x08234634 _ZN13CRouteSectionC1Ev=0x0822da18 _ZN14CRouteSectionsC1Ev=0x0822c504 _ZN15CNdlManagerBaseC2Ev=0x08234292 _ZN6CWayIdC1Ev=0x0820827c _ZN9CNdlTableC1Ev=0x082342ec _ZN9CWayTableC1Ev=0x08209a08 _ZTV11CNdlManager=0x0942595c _ZTV14CRouteSections=0x09423e78 */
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

private:
    int m_values[3];
};

class CWayTable {
public:
    CWayTable();

private:
    int m_values[6];
};

class CRouteSection {
public:
    CRouteSection();

private:
    int m_values[137];
};

class CRouteSections {
public:
    CRouteSections();
    virtual ~CRouteSections();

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
    int m_count;
    int m_last;
    CWayTable m_table;
    CWayId m_ids[120];
    int m_sectionCount;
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

int assertFailed(int level, const char *file, int line) __asm__("FUN_08e8ba78");

class CNdlFileKeyBase {
public:
    CNdlFileKeyBase();

private:
    int m_values[13];
};

extern const char s_bufferFile[] __asm__("s_09426138");

class CNdlFileBuffer {
public:
    CNdlFileBuffer();
    virtual ~CNdlFileBuffer();

private:
    CNdlFileKeyBase m_key;
    int m_size;
    int m_position;
    char m_data[66044];
};

struct CNdlAlignedBuffer {
    CNdlAlignedBuffer();

    char *m_buffer;
};
