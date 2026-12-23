/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 _ZN5CTwidC1Ev=0x082866dc _ZN10CRGSegInfoC1Ev=0x08296530 _ZN10CRGSegInfoC1ERK5CTwid=0x082964e4 _ZN10CRGSegInfoC1ERK5CTwidh=0x082962b0 _ZN10CRGSegInfoC1ERK5CTwidRK14SSegmentRecord=0x08296454 _ZN10CRGSegInfoC1ERKS_=0x0829635c */
#include "CRGSegInfo.h"

CRGSegInfo::CRGSegInfo(const CTwid &twid, unsigned char mode) : m_twid(twid), m_valid(1)
{
    SSegmentQuery query;
    query.m_id = twid.m_id;
    query.m_mode = mode;
    readSegment(&query, this);
}

CRGSegInfo::CRGSegInfo(const CRGSegInfo &other) : m_valid(other.m_valid)
{
    *this = other;
}

void CRGSegInfo::set(const CTwid &twid)
{
    SSegmentAnswer answer;
    reset(1);
    if (twid.m_id) {
        m_twid = twid;
        if (querySegment(m_twid.m_id, 0, &answer))
            m_valid = 0;
        else
            m_valid = readSegment(&answer.m_query, this) >= 0;
    }
}

CRGSegInfo::CRGSegInfo(const CTwid &twid, const SSegmentRecord &record) : m_valid(0)
{
    if (!isEmptyRecord(record.m_0)) {
        set(twid);
    } else {
        m_twid = twid;
        m_valid = 1;
        memcpy(&m_record, &record, sizeof(m_record));
    }
}

CRGSegInfo::CRGSegInfo(const CTwid &twid) : m_valid(0)
{
    set(twid);
}

CRGSegInfo::CRGSegInfo() : m_valid(0)
{
    reset(0);
}

void CRGSegInfo::load()
{
    CTwid twid = m_twid;
    set(twid);
}

void CRGSegInfo::setTwid(const CTwid &twid)
{
    if (m_twid.m_id != twid.m_id) {
        m_twid = twid;
        m_valid = 0;
    }
}

int CRGSegInfo::length()
{
    if (!m_valid)
        load();
    return m_record.m_4;
}

int CRGSegInfo::isUsable()
{
    int usable = 0;
    if (id() && id() != 1)
        usable = 1;
    return usable;
}

struct SLanguage;

SLanguage *currentLanguage() __asm__("FUN_08edb268");
int readStreetName(SLanguage *language, char *name, int size, int id, int part) __asm__("FUN_08edd174");

void CRGSegInfo::setNamed(const CTwid &twid)
{
    clearRecord(&m_record);
    m_twid = twid;
    m_valid = 1;
    if (readStreetName(currentLanguage(), m_record.m_name, sizeof(m_record.m_name), m_twid.m_id, 0))
        m_record.m_name[0] = 0;
}

void CRGSegInfo::set(const CTwid &twid, const SSegmentQuery &query)
{
    SSegmentAnswer answer;
    reset(1);
    if (twid.m_id) {
        m_twid = twid;
        if (query.m_id != m_twid.m_id) {
            if (querySegment(m_twid.m_id, 0, &answer))
                m_valid = 0;
            else
                m_valid = readSegment(&answer.m_query, this) >= 0;
        } else {
            m_valid = readSegment(&query, this) >= 0;
        }
    }
}

void CRGSegInfo::copyRecord(SSegmentRecord *record, int complete)
{
    if (complete) {
        if (!m_valid)
            load();
        if (m_valid)
            memcpy(record, &m_record, sizeof(m_record));
        else
            clearRecord(record);
    } else {
        memcpy(record, &m_record, sizeof(m_record));
    }
}
