#ifndef NAVLISTRECORD_H
#define NAVLISTRECORD_H

struct SNavListRecord {
    enum { MAX_SIZE = 896, MIN_SPACE = 280, HEADER_SIZE = 12 };

    unsigned short m_size;
    unsigned char m_option;
    unsigned short m_4;
    unsigned short m_type;
    unsigned m_id;
    char m_text[1];
};

struct SNavListRecords {
    const SNavListRecord *first() const __asm__("FUN_08e59d2c");
    SNavListRecord *first() __asm__("FUN_08e59d2c");

    unsigned m_count;
};

const SNavListRecord *nextRecord(const SNavListRecord *record) __asm__("FUN_08e59d40");
SNavListRecord *addRecord(SNavListRecord *record, SNavListRecords *records) __asm__("FUN_08e59f38");
void clearRecord(SNavListRecord *record) __asm__("FUN_08e59ee8");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

#endif
