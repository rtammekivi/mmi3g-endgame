#ifndef CGMMERIPMETADATA_H
#define CGMMERIPMETADATA_H

#pragma interface

#include "CHBString.h"

struct CRipDate {
    unsigned short m_year;
    unsigned char m_month;
    unsigned char m_day;
};

struct CRipMetadata {
    CRipMetadata();
    CRipMetadata(const CRipMetadata &other);
    ~CRipMetadata() {}

    int m_type;
    CHBString m_text;
    union {
        unsigned long long m_number;
        CRipDate m_date;
    };
};

class CRipMetadataList {
public:
    CRipMetadataList();
    ~CRipMetadataList();
    int count() const { return m_count; }
    const CRipMetadata &operator[](int index) const __asm__("FUN_083d9184");
    void append(const CRipMetadata &metadata) __asm__("FUN_083e0d20");

private:
    int m_count;
    int m_capacity;
    CRipMetadata *m_data;
    CRipMetadata m_default;
};

struct CRipFileMetadata {
    unsigned long long m_fileId;
    CRipMetadataList m_metadata;
};

class CRipFileMetadataList {
public:
    int count() const { return m_count; }
    const CRipFileMetadata &operator[](int index) const __asm__("FUN_083d91f4");

private:
    int m_count;
    int m_capacity;
    CRipFileMetadata *m_data;
    CRipFileMetadata m_default;
};

#endif
