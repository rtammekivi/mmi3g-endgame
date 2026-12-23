#ifndef NAV_CRGSEGINFO_H
#define NAV_CRGSEGINFO_H

extern "C" void *memset(void *s, int c, unsigned int n);
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

class CTwid {
public:
    CTwid();

    int m_id;
    int m_direction;
};

struct SSegmentRecord {
    SSegmentRecord() { memset(this, 0, sizeof(*this)); }

    int m_0;
    unsigned short m_4;
    char m_6;
    char m_name[224];
    char m_231[13];
};

struct SSegmentQuery {
    int m_id;
    char m_4[12];
    unsigned int m_16 : 10;
    unsigned int m_type : 3;
    unsigned int m_19 : 19;
    char m_20[8];
    char m_mode;
    unsigned int m_noPosition : 1;
    char m_32[24];
};

class CRGSegInfo {
public:
    CRGSegInfo();
    CRGSegInfo(const CTwid &twid);
    CRGSegInfo(const CTwid &twid, unsigned char mode);
    CRGSegInfo(const CTwid &twid, const SSegmentRecord &record);
    CRGSegInfo(const CRGSegInfo &other);

    CRGSegInfo &operator=(const CRGSegInfo &other) __asm__("FUN_08296310");
    void reset(int valid) __asm__("FUN_082963a8");
    void set(const CTwid &twid) __asm__("FUN_082963e0");
    void load() __asm__("FUN_08296578");
    int id() __asm__("FUN_082966e8");
    int isUsable() __asm__("FUN_08296748");
    void set(const CTwid &twid, const SSegmentQuery &query) __asm__("FUN_08296780");
    void copyRecord(SSegmentRecord *record, int complete) __asm__("FUN_08296950");
    void setTwid(const CTwid &twid) __asm__("FUN_08296814");
    void setNamed(const CTwid &twid) __asm__("FUN_08296840");
    int length() __asm__("FUN_082968f0");

    SSegmentRecord m_record;
    CTwid m_twid;
    int m_valid;
};

struct SSegmentAnswer {
    char m_0[12];
    SSegmentQuery m_query;
};

int readSegment(const SSegmentQuery *query, CRGSegInfo *info) __asm__("FUN_0829620c");
int querySegment(int id, int direction, SSegmentAnswer *answer) __asm__("FUN_0829bd80");
void clearRecord(SSegmentRecord *record) __asm__("FUN_08edb8fc");
int isEmptyRecord(int id) __asm__("FUN_08edb8a0");

#endif
